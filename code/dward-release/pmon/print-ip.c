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
    "@(#) $Header: /home/vramaiitkgp/lever_backup/h/ficus-cvsroot/defcom/code/dward-release/pmon/Attic/print-ip.c,v 1.1.1.1 2003/02/12 01:11:20 max Exp $ (LBL)";
#endif

/* IP packet is examined to determine source and destination addresses and ports and then
   the report is sent to monitor object */
#ifdef HAVE_CONFIG_H
#include "config.h"
#endif

#include <sys/param.h>
#include <sys/time.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "addrtoname.h"
#include "interface.h"
#include "extract.h"			/* must come after interface.h */
#include "ip.h"
#include "conn_stats.h"

/* Holds value of IP protocol field */
int ip_protocol;

extern void report_monitor(double, char*, int, char*, int, int, int, int);

/* Compatibility */
#ifndef	IPPROTO_ND
#define	IPPROTO_ND	77
#endif

/*
 * compute an IP header checksum.
 * don't modifiy the packet.
 */
u_short
in_cksum(const u_short *addr, register int len, int csum)
{
	int nleft = len;
	const u_short *w = addr;
	u_short answer;
	int sum = csum;

 	/*
	 *  Our algorithm is simple, using a 32 bit accumulator (sum),
	 *  we add sequential 16 bit words to it, and at the end, fold
	 *  back all the carry bits from the top 16 bits into the lower
	 *  16 bits.
 	 */
	while (nleft > 1)  {
		sum += *w++;
		nleft -= 2;
	}
	if (nleft == 1)
		sum += htons(*(u_char *)w<<8);

	/*
	 * add back carry outs from top 16 bits to low 16 bits
	 */
	sum = (sum >> 16) + (sum & 0xffff);	/* add hi 16 to low 16 */
	sum += (sum >> 16);			/* add carry */
	answer = ~sum;				/* truncate to 16 bits */
	return (answer);
}

/*
 * print an IP datagram.
 */
void
ip_print(register const u_char *bp, register u_int length, double curtime)
{
	register const struct ip *ip;
	register u_int hlen, len, len0, plen, off;
	register const u_char *cp;
	u_char nh;
	char source[17], destination[17];
	int sport = 0, dport = 0;
	int advance;
	int protocol = OTHER;
	u_int8_t tos = 0;
	ip = (const struct ip *)bp;
	tos = *(bp+1);
#ifdef LBL_ALIGN
	/*
	 * If the IP header is not aligned, copy into abuf.
	 * This will never happen with BPF.  It does happen raw packet
	 * dumps from -r.
	 */
	if ((long)ip & 3) {
	  static u_char *abuf = NULL;
	  static int didwarn = 0;
	  
	  if (abuf == NULL) {
	    abuf = (u_char *)malloc(snaplen);
	    //monmemory += snaplen;
	    if (abuf == NULL)
	      return;
	  }
	  memcpy((char *)abuf, (char *)ip, min(length, snaplen));
	  snapend += abuf - (u_char *)ip;
	  packetp = abuf;
	  ip = (struct ip *)abuf;
	}
#endif
	if ((u_char *)(ip + 1) > snapend) {
	  return;
	}
	if (length < sizeof (struct ip)) {
	  return;
	}
	hlen = IP_HL(ip) * 4;
	if (hlen < sizeof (struct ip)) {
	  return;
	}

	len = ntohs(ip->ip_len);
	len -= hlen;
	len0 = len;

	/*
	 * If this is fragment zero, hand it to the next higher
	 * level protocol.
	 */
	off = ntohs(ip->ip_off);
	if ((off & 0x1fff) == 0) {
	  cp = (const u_char *)ip + hlen;
	  nh = ip->ip_p;
	  plen = ntohs(ip->ip_len);
	  
#ifndef IPPROTO_SCTP
#define IPPROTO_SCTP 132
#endif
	  
	  if (nh != IPPROTO_TCP && nh != IPPROTO_UDP &&
	      nh != IPPROTO_SCTP) {
	    /* Only address pairs are known, but we will not print them now */
	    strcpy(source, ipaddr_string(&ip->ip_src));
	    strcpy(destination,ipaddr_string(&ip->ip_dst));
	  }

again:
	  ip_protocol = nh;
	  switch (nh) {

#ifndef IPPROTO_AH
#define IPPROTO_AH	51
#endif
	  case IPPROTO_AH:
	    nh = *cp;
	    advance = ah_print(cp, (const u_char *)ip);
	    cp += advance;
	    len -= advance;
	    goto again;

#ifndef IPPROTO_ESP
#define IPPROTO_ESP	50
#endif
	  case IPPROTO_ESP:
	    {
	      int enh, padlen;
	      advance = esp_print(cp, (const u_char *)ip, &enh, &padlen);
	      cp += advance;
	      len -= advance + padlen;
	      if (enh < 0)
		break;
	      nh = enh & 0xff;
	      goto again;
	    }

#ifndef IPPROTO_IPCOMP
#define IPPROTO_IPCOMP	108
#endif
	  case IPPROTO_IPCOMP:
	    {
	      int enh;
	      advance = ipcomp_print(cp, (const u_char *)ip, &enh);
	      cp += advance;
	      len -= advance;
	      if (enh < 0)
		break;
	      nh = enh & 0xff;
	      goto again;
	    }

	  case IPPROTO_SCTP:
	    sctp_print(cp, (const u_char *)ip, len, source, &sport, destination, &dport);
	    break;
	    
	  case IPPROTO_TCP:
	    tcp_print(cp, len, (const u_char *)ip, (off &~ 0x6000), source, &sport, destination, &dport);
	    protocol = TCP;
	    break;
	    
	  case IPPROTO_UDP:
	    udp_print(cp, len, (const u_char *)ip, (off &~ 0x6000), source, &sport, destination, &dport);
	    protocol = UDP;
	    break;
	    
	  case IPPROTO_ICMP:
	    protocol = ICMP;
	    break;
	    
#ifndef IPPROTO_IGRP
#define IPPROTO_IGRP 9
#endif
	  case IPPROTO_IGRP:
	    break;
	    
	  case IPPROTO_ND:
	    break;
	    
	  case IPPROTO_EGP:
	    break;
	    
#ifndef IPPROTO_OSPF
#define IPPROTO_OSPF 89
#endif
	  case IPPROTO_OSPF:
	    break;
	    
#ifndef IPPROTO_IGMP
#define IPPROTO_IGMP 2
#endif
	  case IPPROTO_IGMP:
	    break;
	    
	  case 4:
	    ip_print(cp, len, curtime);
	    break;
	  }
	  //free(ip);
	  report_monitor(curtime,source,sport,destination,dport,plen,protocol,tos);
	}
}





