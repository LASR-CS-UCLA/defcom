/*
 * Copyright (c) 1992, 1993, 1994, 1995, 1996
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
    "@(#) $Header: /home/vramaiitkgp/lever_backup/h/ficus-cvsroot/defcom/code/dward-release/pmon/Attic/print-sunrpc.c,v 1.1.1.1 2003/02/12 01:11:20 max Exp $ (LBL)";
#endif

#ifdef HAVE_CONFIG_H
#include "config.h"
#endif

#include <sys/param.h>
#include <sys/time.h>
#include <sys/socket.h>

struct mbuf;
struct rtentry;

#include <netinet/in.h>

#include <rpc/rpc.h>
#ifdef HAVE_RPC_RPCENT_H
#include <rpc/rpcent.h>
#endif
#include <rpc/pmap_prot.h>

#include <ctype.h>
#include <netdb.h>
#include <stdio.h>
#include <string.h>

#include "interface.h"
#include "addrtoname.h"
#include "ip.h"

void
sunrpcrequest_print(register const u_char *bp, register u_int length,
		    register const u_char *bp2, 
		    char* source, int* sport, char* destination, int* dport)
{
	register const struct rpc_msg *rp;
	register const struct ip *ip;
	char srcid[20], dstid[20];	/*fits 32bit*/

	rp = (struct rpc_msg *)bp;

	snprintf(srcid, sizeof(srcid), "0x%x",
		 (u_int32_t)ntohl(rp->rm_xid));
	snprintf(dstid, sizeof(dstid), "0x%x", PMAPPORT);
       

	switch (IP_V((struct ip *)bp2)) {
	case 4:
	  ip = (struct ip *)bp2;
	  /* Address/port pairs */
	  strcpy(source,ipaddr_string(&ip->ip_src));
	  *sport = atoi(srcid);
	  strcpy(destination,ipaddr_string(&ip->ip_dst));
	  *sport = atoi(dstid);
	  break;
	default:
	  break;
	}
}



