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
    "@(#) $Header: /home/vramaiitkgp/lever_backup/h/ficus-cvsroot/defcom/code/dward-release/pmon/Attic/print-tcp.c,v 1.1.1.1 2003/02/12 01:11:20 max Exp $ (LBL)";
#endif

#ifdef HAVE_CONFIG_H
#include "config.h"
#endif

#include <sys/param.h>
#include <sys/time.h>

#include <rpc/rpc.h>

#include <netinet/in.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>

#include "interface.h"
#include "addrtoname.h"
#include "extract.h"

#include "tcp.h"

#include "ip.h"

/* Holds value of TCP protocol field */
int tcp_protocol;

/* Printing part
   static void print_tcp_rst_data(register const u_char *sp, u_int length);
*/
#define MAX_RST_DATA_LEN	30

struct tha {
	struct in_addr src;
	struct in_addr dst;
	u_int port;
};

/* These tcp optinos do not have the size octet */
#define ZEROLENOPT(o) ((o) == TCPOPT_EOL || (o) == TCPOPT_NOP)

#ifndef TELNET_PORT
#define TELNET_PORT	23
#endif
#ifndef BGP_PORT
#define BGP_PORT	179
#endif
#define NETBIOS_SSN_PORT 139
#ifndef PPTP_PORT
#define PPTP_PORT	1723
#endif
#define BXXP_PORT        10288
#ifndef NFS_PORT
#define NFS_PORT	2049
#endif

void
tcp_print(register const u_char *bp, register u_int length,
	  register const u_char *bp2, int fragmented,
	  char* source, int* spt, char* destination, int* dpt)
{
	register const struct tcphdr *tp;
	register const struct ip *ip;
	register u_char flags;
	register int hlen;
	register char ch;
	u_int16_t sport, dport, win, urp;
	u_int32_t seq, ack, thseq, thack;
	int threv;
	tp = (struct tcphdr *)bp;
	ip = (struct ip *)bp2;
	ch = '\0';
	if (!TTEST(tp->th_dport)) {
	  /* Address pairs, no ports*/
	  strcpy(source,ipaddr_string(&ip->ip_src));
	  strcpy(destination,ipaddr_string(&ip->ip_dst));
	  return;
	}

	sport = ntohs(tp->th_sport);
	dport = ntohs(tp->th_dport);
	*spt = sport;
	*dpt = dport;

	hlen = TH_OFF(tp) * 4;

	/*
	 * If data present and NFS port used, assume NFS.
	 * Pass offset of data plus 4 bytes for RPC TCP msg length
	 * to NFS print routines.
	 */
	if (ip->ip_p == IPPROTO_TCP) {
	  /* Address/port pairs */
	  strcpy(source,ipaddr_string(&ip->ip_src));
	  strcpy(destination,ipaddr_string(&ip->ip_dst));
	  *spt = atoi(tcpport_string(sport));
	  *dpt = atoi(tcpport_string(dport));
	} else {
	  /* Port pairs only */
	  *spt = atoi(tcpport_string(sport));
	  *dpt = atoi(tcpport_string(dport));
	}

	TCHECK(*tp);

	seq = (u_int32_t)ntohl(tp->th_seq);
	ack = (u_int32_t)ntohl(tp->th_ack);
	win = ntohs(tp->th_win);
	urp = ntohs(tp->th_urp);

	if ((flags = tp->th_flags) & (TH_SYN|TH_FIN|TH_RST|TH_PUSH|
				      TH_ECNECHO|TH_CWR)) {
	}
	thseq = thack = threv = 0;
	if (hlen > length) {
	  return;
	}


	length -= hlen;
	/*
	 * Handle any options.
	 */
	if ((hlen -= sizeof(*tp)) > 0) {
		register const u_char *cp;
		register int i, opt, len, datalen;

		cp = (const u_char *)tp + sizeof(*tp);
		ch = '<';
		while (hlen > 0) {
			TCHECK(*cp);
			opt = *cp++;
			if (ZEROLENOPT(opt))
				len = 1;
			else {
				TCHECK(*cp);
				len = *cp++;	
				if (len < 2 || len > hlen)
					goto bad;
				--hlen;		
			}
			--hlen;			
			datalen = 0;

/* Bail if "l" bytes of data are not left or were not captured  */
#define LENCHECK(l) { if ((l) > hlen) goto bad; TCHECK2(*cp, l); }

			switch (opt) {

			case TCPOPT_MAXSEG:
				datalen = 2;
				LENCHECK(datalen);
				break;

			case TCPOPT_EOL:
				break;

			case TCPOPT_NOP:
				break;

			case TCPOPT_WSCALE:
				datalen = 1;
				LENCHECK(datalen);
				break;

			case TCPOPT_SACKOK:
				break;

			case TCPOPT_SACK:
				datalen = len - 2;
				if (datalen % 8 != 0) {
				} else {
				  u_int32_t s, e;
				  for (i = 0; i < datalen; i += 8) {
				    LENCHECK(i + 4);
				    s = EXTRACT_32BITS(cp + i);
				    LENCHECK(i + 8);
				    e = EXTRACT_32BITS(cp + i + 4);
				    if (threv) {
				      s -= thseq;
				      e -= thseq;
				    } else {
				      s -= thack;
				      e -= thack;
				    }
				  }
				}
				break;

			case TCPOPT_ECHO:
				datalen = 4;
				LENCHECK(datalen);
				break;

			case TCPOPT_ECHOREPLY:
				datalen = 4;
				LENCHECK(datalen);
				break;

			case TCPOPT_TIMESTAMP:
				datalen = 8;
				LENCHECK(4);
				LENCHECK(datalen);
				break;

			case TCPOPT_CC:
				datalen = 4;
				LENCHECK(datalen);
				break;

			case TCPOPT_CCNEW:
				datalen = 4;
				LENCHECK(datalen);
				break;

			case TCPOPT_CCECHO:
				datalen = 4;
				LENCHECK(datalen);
				break;

			default:
				datalen = len - 2;
				for (i = 0; i < datalen; ++i) {
					LENCHECK(i);
				}
				break;
			}

			cp += datalen;
			hlen -= datalen;

			/* Check specification against observed length */
			++datalen;			/* option octet */
			if (!ZEROLENOPT(opt))
				++datalen;		/* size octet */
			ch = ',';
			if (opt == TCPOPT_EOL)
				break;
		}
	}

	if (length <= 0)
		return;

	/*
	 * Decode payload if necessary.
	 */
	bp += TH_OFF(tp) * 4;
	if (flags & TH_RST) {
	} else {
		if (sport == TELNET_PORT || dport == TELNET_PORT) {
		} else if (sport == BGP_PORT || dport == BGP_PORT)
		  tcp_protocol = PROTO_BGP;
		else if (sport == PPTP_PORT || dport == PPTP_PORT)
		  tcp_protocol = PROTO_PPTP;
		else if (sport == NETBIOS_SSN_PORT || dport == NETBIOS_SSN_PORT)
		  tcp_protocol = PROTO_NTB;
		else if (sport == BXXP_PORT || dport == BXXP_PORT)
		  tcp_protocol = PROTO_BXXP;
		else if (length > 2 &&
		    (sport == NAMESERVER_PORT || dport == NAMESERVER_PORT)) {
			/* TCP DNS query has 2byte length at the head */
		              tcp_protocol = PROTO_NS;
		}
	}
	return;
 bad:
	return;
 trunc:
	return;
}








