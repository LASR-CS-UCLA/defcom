/*
 * Copyright (c) 1988, 1989, 1990, 1991, 1992, 1993, 1994, 1995, 1996, 1997
 *	The Regents of the University of California.  All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that: (1) source code distributions
 * retain the above copyright notice and this paragraph in its entirety, (2)
 * distributions including binary code include the above copyright notice and
 * this paragraph in its entirety in the documentation or other materials
 * provided with the distribution, and (3) all advertising materials mentioning
 * features or use of this software display the following acknowledgement:
 * ``This product includes software developed by the University of California,
 * Lawrence Berkeley Laboratory and its contributors.'' Neither the name of
 * the University nor the names of its contributors may be used to endorse
 * or promote products derived from this software without specific prior
 * written permission.
 * THIS SOFTWARE IS PROVIDED ``AS IS'' AND WITHOUT ANY EXPRESS OR IMPLIED
 * WARRANTIES, INCLUDING, WITHOUT LIMITATION, THE IMPLIED WARRANTIES OF
 * MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.
 */

#ifndef lint
static const char rcsid[] =
    "@(#) $Header: /home/vramaiitkgp/lever_backup/h/ficus-cvsroot/defcom/code/dward-release/pmon/Attic/print-udp.c,v 1.1.1.1 2003/02/12 01:11:20 max Exp $ (LBL)";
#endif

#ifdef HAVE_CONFIG_H
#include "config.h"
#endif

#include <sys/param.h>
#include <sys/time.h>

#include <netinet/in.h>

#ifdef SEGSIZE
#undef SEGSIZE
#endif
#include <arpa/tftp.h>

#include <rpc/rpc.h>

#include <stdio.h>
#include <string.h>

#include "interface.h"
#include "addrtoname.h"
#include "appletalk.h"

#include "udp.h"

#include "ip.h"

//#include "nameser.h"
#include "nfs.h"
//#include "bootp.h"

/* Holds value of UDP protocol field */
int udp_protocol;

struct rtcphdr {
	u_int16_t rh_flags;	/* T:2 P:1 CNT:5 PT:8 */
	u_int16_t rh_len;	/* length of message (in words) */
	u_int32_t rh_ssrc;	/* synchronization src id */
};

typedef struct {
	u_int32_t upper;	/* more significant 32 bits */
	u_int32_t lower;	/* less significant 32 bits */
} ntp64;

/*
 * Sender report.
 */
struct rtcp_sr {
	ntp64 sr_ntp;		/* 64-bit ntp timestamp */
	u_int32_t sr_ts;	/* reference media timestamp */
	u_int32_t sr_np;	/* no. packets sent */
	u_int32_t sr_nb;	/* no. bytes sent */
};

/*
 * Receiver report.
 * Time stamps are middle 32-bits of ntp timestamp.
 */
struct rtcp_rr {
	u_int32_t rr_srcid;	/* sender being reported */
	u_int32_t rr_nl;	/* no. packets lost */
	u_int32_t rr_ls;	/* extended last seq number received */
	u_int32_t rr_dv;	/* jitter (delay variance) */
	u_int32_t rr_lsr;	/* orig. ts from last rr from this src  */
	u_int32_t rr_dlsr;	/* time from recpt of last rr to xmit time */
};

/*XXX*/
#define RTCP_PT_SR	200
#define RTCP_PT_RR	201
#define RTCP_PT_SDES	202
#define RTCP_SDES_CNAME	1
#define RTCP_SDES_NAME	2
#define RTCP_SDES_EMAIL	3
#define RTCP_SDES_PHONE	4
#define RTCP_SDES_LOC	5
#define RTCP_SDES_TOOL	6
#define RTCP_SDES_NOTE	7
#define RTCP_SDES_PRIV	8
#define RTCP_PT_BYE	203
#define RTCP_PT_APP	204

/* XXX probably should use getservbyname() and cache answers */
#define TFTP_PORT 69		/*XXX*/
#define KERBEROS_PORT 88	/*XXX*/
#define SUNRPC_PORT 111		/*XXX*/
#define SNMP_PORT 161		/*XXX*/
#define NTP_PORT 123		/*XXX*/
#define SNMPTRAP_PORT 162	/*XXX*/
#define ISAKMP_PORT 500		/*XXX*/
#define TIMED_PORT 525		/*XXX*/
#define RIP_PORT 520		/*XXX*/
#define KERBEROS_SEC_PORT 750	/*XXX*/
#define L2TP_PORT 1701		/*XXX*/
#define ISAKMP_PORT_USER1 7500	/*XXX - nonstandard*/
#define ISAKMP_PORT_USER2 8500	/*XXX - nonstandard*/
#define RX_PORT_LOW 7000	/*XXX*/
#define RX_PORT_HIGH 7009	/*XXX*/
#define NETBIOS_NS_PORT   137
#define NETBIOS_DGRAM_PORT   138
#define CISCO_AUTORP_PORT 496	/*XXX*/
#define RADIUS_PORT 1645
#define RADIUS_NEW_PORT 1812
#define RADIUS_ACCOUNTING_PORT 1646
#define RADIUS_NEW_ACCOUNTING_PORT 1813
#define LWRES_PORT		921
#define ZEPHYR_SRV_PORT		2103
#define ZEPHYR_CLT_PORT		2104

void
udp_print(register const u_char *bp, u_int length,
	  register const u_char *bp2, int fragmented,
	  char* source, int* spt, char* destination, int* dpt)
{
	register const struct udphdr *up;
	register const struct ip *ip;
	register const u_char *cp;
	register const u_char *ep = bp + length;
	u_int16_t sport, dport, ulen;
	register struct rpc_msg *rp;
	enum msg_type direction;
	

	if (ep > snapend)
		ep = snapend;
	up = (struct udphdr *)bp;
	ip = (struct ip *)bp2;
	cp = (u_char *)(up + 1);
	if (cp > snapend) {
	  /* Address pairs only */
	  strcpy(source, ipaddr_string(&ip->ip_src));
	  strcpy(destination, ipaddr_string(&ip->ip_dst)); 
	  return;
	}
	if (length < sizeof(struct udphdr)) {
	  /* Address pairs only */
	  strcpy(source, ipaddr_string(&ip->ip_src));
	  strcpy(destination, ipaddr_string(&ip->ip_dst)); 
	  return;
	}
	length -= sizeof(struct udphdr);

	sport = ntohs(up->uh_sport);
	dport = ntohs(up->uh_dport);
	*spt = sport;
	*dpt = dport;
	ulen = ntohs(up->uh_ulen);
	if (ulen < 8) {
	  /* Address pairs only */
	  strcpy(source, ipaddr_string(&ip->ip_src));
	  strcpy(destination, ipaddr_string(&ip->ip_dst)); 
	  return;
	}
	if (packettype) {
	  register struct rpc_msg *rp;
	  enum msg_type direction;
	  
	  switch (packettype) {
	    
	  case PT_VAT:
	    udp_protocol = PROTO_VAT;
	    /* Address/port pairs */
	    strcpy(source, ipaddr_string(&ip->ip_src));
	    strcpy(destination, ipaddr_string(&ip->ip_dst)); 
	    *spt = atoi(udpport_string(sport));
	    *dpt = atoi(udpport_string(dport));
	    break;

	  case PT_WB:
	    udp_protocol = PROTO_WB;
	    /* Address/port pairs */
	    strcpy(source, ipaddr_string(&ip->ip_src));
	    strcpy(destination, ipaddr_string(&ip->ip_dst)); 
	    *spt = atoi(udpport_string(sport));
	    *dpt = atoi(udpport_string(dport));
	    break;

	  case PT_RPC:
	    udp_protocol = PROTO_RP;
	    rp = (struct rpc_msg *)(up + 1);
	    direction = (enum msg_type)ntohl(rp->rm_direction);
	    if (direction == CALL)
	      sunrpcrequest_print((u_char *)rp, length,
				  (u_char *)ip, source, spt, destination, dpt);
	    else
	      nfsreply_print((u_char *)rp, length,
			     (u_char *)ip,source, spt, destination, dpt);
	    break;
	    
	  case PT_RTP:
	    udp_protocol = PROTO_RTP;
	    /* Address/port pairs */
	    strcpy(source, ipaddr_string(&ip->ip_src));
	    strcpy(destination, ipaddr_string(&ip->ip_dst)); 
	    *spt = atoi(udpport_string(sport));
	    *dpt = atoi(udpport_string(dport));
	    break;

	  case PT_RTCP:
	    udp_protocol = PROTO_RTCP;
	    /* Address/port pairs */
	    strcpy(source, ipaddr_string(&ip->ip_src));
	    strcpy(destination, ipaddr_string(&ip->ip_dst)); 
	    *spt = atoi(udpport_string(sport));
	    *dpt = atoi(udpport_string(dport));
	    break;
	  case PT_SNMP:
	    udp_protocol = PROTO_SNMP;
	  /* Address/port pairs */
	    strcpy(source, ipaddr_string(&ip->ip_src));
	    strcpy(destination, ipaddr_string(&ip->ip_dst)); 
	    *spt = atoi(udpport_string(sport));
	    *dpt = atoi(udpport_string(dport));
	    break;
	  case PT_CNFP:
	    udp_protocol = PROTO_CNFP;
	    /* Address/port pairs */
	    strcpy(source, ipaddr_string(&ip->ip_src));
	    strcpy(destination, ipaddr_string(&ip->ip_dst)); 
	    *spt = atoi(udpport_string(sport));
	    *dpt = atoi(udpport_string(dport));
	    break;
	  }
	  return;
	}

	rp = (struct rpc_msg *)(up + 1); 
	if (TTEST(rp->rm_direction)) { 
	  direction = (enum msg_type)ntohl(rp->rm_direction);
	  if (dport == NFS_PORT && direction == CALL) {
	    nfsreq_print((u_char *)rp, length,
			 (u_char *)ip,source, spt, destination, dpt); 
	    return; 
	  } 
	  if (sport == NFS_PORT && direction == REPLY) {
	    nfsreply_print((u_char *)rp, length,
			   (u_char *)ip,source, spt, destination, dpt);
	    return;
	  }
#ifdef notdef
	  if (dport == SUNRPC_PORT && direction == CALL) {
	    sunrpcrequest_print((u_char *)rp, length, (u_char *)ip,
				source, spt, destination, dpt);
	    return;
	  }
#endif
	}
	if (TTEST(((struct LAP *)cp)->type) &&
	    ((struct LAP *)cp)->type == lapDDP &&
	    (atalk_port(sport) || atalk_port(dport))) {
	  llap_print(cp, length, source, spt, destination, dpt);
	  return;
	}
	if (ip->ip_p == IPPROTO_UDP) {
	  /* Address/port pairs */
	  strcpy(source, ipaddr_string(&ip->ip_src));
	  strcpy(destination, ipaddr_string(&ip->ip_dst)); 
	  *spt = atoi(udpport_string(sport));
	  *dpt = atoi(udpport_string(dport));
	} else {
	  /* Port pairs only */
	  *spt = atoi(udpport_string(sport));
	  *dpt = atoi(udpport_string(dport));
	}
	
#define ISPORT(p) (dport == (p) || sport == (p))
	if (ISPORT(NAMESERVER_PORT))
	  udp_protocol = PROTO_NS;
	else if (ISPORT(TIMED_PORT))
	  udp_protocol = PROTO_TIMED;
	else if (ISPORT(TFTP_PORT))
	  udp_protocol = PROTO_TFTP;
	else if (ISPORT(RIP_PORT))
	  udp_protocol = PROTO_RIP;
	else if (ISPORT(ISAKMP_PORT))
	  udp_protocol = PROTO_ISAKMP;
	else if (ISPORT(ISAKMP_PORT_USER1) || ISPORT(ISAKMP_PORT_USER2))
	  udp_protocol = PROTO_ISAKMP;
	else if (ISPORT(SNMP_PORT) || ISPORT(SNMPTRAP_PORT))
	  udp_protocol = PROTO_SNMP;
	else if (ISPORT(NTP_PORT))
	  udp_protocol = PROTO_NTP;
	else if (ISPORT(KERBEROS_PORT) || ISPORT(KERBEROS_SEC_PORT))
	  udp_protocol = PROTO_KRB;
	else if (ISPORT(L2TP_PORT))
	  udp_protocol = PROTO_L2TP;
	else if (ISPORT(NETBIOS_NS_PORT))
	  udp_protocol = PROTO_NTB;
	else if (ISPORT(NETBIOS_DGRAM_PORT))
	  udp_protocol = PROTO_NTB;
	else if (dport == 3456)
	  udp_protocol = PROTO_VAT;
	else if (ISPORT(ZEPHYR_SRV_PORT) || ISPORT(ZEPHYR_CLT_PORT))
	  udp_protocol = PROTO_ZEPHYR;
	/*
	 * Since there are 10 possible ports to check, I think
	 * a <> test would be more efficient
	 */
	else if ((sport >= RX_PORT_LOW && sport <= RX_PORT_HIGH) ||
		 (dport >= RX_PORT_LOW && dport <= RX_PORT_HIGH))
	  udp_protocol = PROTO_RX;
	/*
	 * Kludge in test for whiteboard packets.
	 */
	else if (dport == 4567)
	  udp_protocol = PROTO_WB;
	else if (ISPORT(CISCO_AUTORP_PORT))
	  udp_protocol = PROTO_CISCO;
	else if (ISPORT(RADIUS_PORT) ||
		 ISPORT(RADIUS_NEW_PORT) ||
		 ISPORT(RADIUS_ACCOUNTING_PORT) || 
		 ISPORT(RADIUS_NEW_ACCOUNTING_PORT) )
	  udp_protocol = PROTO_RADIUS;
	else if (ISPORT(LWRES_PORT))
	  udp_protocol = PROTO_LWRES;
#undef ISPORT
}
