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
 *
 * Format and print AppleTalk packets.
 */

#ifndef lint
static const char rcsid[] =
    "@(#) $Header: /home/vramaiitkgp/lever_backup/h/ficus-cvsroot/defcom/code/dward-release/pmon/Attic/print-atalk.c,v 1.1.1.1 2003/02/12 01:11:20 max Exp $ (LBL)";
#endif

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
#include <netdb.h>		/* for MAXHOSTNAMELEN on some platforms */
#include <pcap.h>

#include "interface.h"
#include "addrtoname.h"
#include "ethertype.h"
#include "extract.h"			/* must come after interface.h */
#include "appletalk.h"

struct aarp {
	u_int16_t	htype, ptype;
	u_int8_t	halen, palen;
	u_int16_t	op;
	u_int8_t	hsaddr[6];
	u_int8_t	psaddr[4];
	u_int8_t	hdaddr[6];
	u_int8_t	pdaddr[4];
};

static const char *ataddr_string(u_short, u_char);
static const char *ddpskt_string(int);

/*
 * Print AppleTalk LLAP packets.
 */
void
llap_print(register const u_char *bp, u_int length, 
	   char* source, int* sport, char* destination, int* dport)
{
  register const struct LAP *lp;
  register const struct atDDP *dp;
  register const struct atShortDDP *sdp;
  u_short snet;
  
  lp = (struct LAP *)bp;
  bp += sizeof(*lp);
  length -= sizeof(*lp);
  switch (lp->type) {
    
  case lapShortDDP:
    if (length < ddpSSize) {
      return;
    }
    sdp = (const struct atShortDDP *)bp;
    /* Address/port pairs */
    strcpy(source, ataddr_string(0, lp->src));
    *sport = atoi(ddpskt_string(sdp->srcSkt));
    strcpy(destination,ataddr_string(0, lp->dst));
    *dport = atoi(ddpskt_string(sdp->dstSkt));
    break;
    
  case lapDDP:
    if (length < ddpSize) {
      return;
    }
    dp = (const struct atDDP *)bp;
    snet = EXTRACT_16BITS(&dp->srcNet);
    strcpy(source, ataddr_string(snet, dp->srcNode));
    *sport = atoi(ddpskt_string(dp->srcSkt));
    strcpy(destination, ataddr_string(EXTRACT_16BITS(&dp->dstNet), dp->dstNode));
    *dport = atoi(ddpskt_string(dp->dstSkt));
    break;
    
  default:
    break;
  }
}

#define HASHNAMESIZE 4096

struct hnamemem {
	int addr;
	char *name;
	struct hnamemem *nxt;
};

static struct hnamemem hnametable[HASHNAMESIZE];

static const char *
ataddr_string(u_short atnet, u_char athost)
{
	register struct hnamemem *tp, *tp2;
	register int i = (atnet << 8) | athost;
	char nambuf[MAXHOSTNAMELEN + 20];

	/*
	 * if this is the first call, see if there's an AppleTalk
	 * number to name map file.
	 */
	for (tp = &hnametable[i & (HASHNAMESIZE-1)]; tp->nxt; tp = tp->nxt)
		if (tp->addr == i)
			return (tp->name);

	/* didn't have the node name -- see if we've got the net name */
	i |= 255;
	for (tp2 = &hnametable[i & (HASHNAMESIZE-1)]; tp2->nxt; tp2 = tp2->nxt)
		if (tp2->addr == i) {
			tp->addr = (atnet << 8) | athost;
			tp->nxt = newhnamemem();
			(void)snprintf(nambuf, sizeof(nambuf), "%s.%d",
			    tp2->name, athost);
			tp->name = strdup(nambuf);
			return (tp->name);
		}

	tp->addr = (atnet << 8) | athost;
	tp->nxt = newhnamemem();
	if (athost != 255)
		(void)snprintf(nambuf, sizeof(nambuf), "%d.%d.%d",
		    atnet >> 8, atnet & 0xff, athost);
	else
		(void)snprintf(nambuf, sizeof(nambuf), "%d.%d", atnet >> 8,
		    atnet & 0xff);
	tp->name = strdup(nambuf);

	return (tp->name);
}

static const char *
ddpskt_string(register int skt)
{
	static char buf[8];

	(void)snprintf(buf, sizeof(buf), "%d", skt);
	return (buf);
}
