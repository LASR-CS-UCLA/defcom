#ifndef __STAMPDEV_H
#define __STAMPDEV_H

/* Major device number */
#define STAMPDEV_MAJOR 150
#define DEFCOMC_MAJOR  151

/* Defines message types from application to kernel */
#define	DIO_SETPEERMARK	     0
#define	DIO_SETMYMARK	     1
#define DIO_CHILD_DISCOVERED 2
#define DIO_SETVICTIM        3
#define DIO_READ             4

/* Stamps DWARD uses to communicate with DefCOM */
#define DWARD_LEGIT   1
#define DWARD_MONITOR 2

/* Used by the oracle, or perfect-knowledge */
#define BAD_PKT  255

#define MAX_NEIGHBORS 4
#define GUI_ADDR "206.117.27.176"
/*
#define GUI_ADDR "131.179.187.109"
#define GUI_ADDR "131.179.32.219"
#define GUI_ADDR "131.179.192.145"
*/

/* for demo hack */
#define VICTIM_ADDR "131.179.189.110"
#define LOOPBACK_ADDR "127.0.0.1"

/* Set this to 0 to disable all rate-limiting */
#define DO_RL 1
/* In bytes per second.  Current demo creates about 1500 legitimate bytes at root */
#define INIT_RL 6000

/* Multiplier, applied every second, to reduce the allocation for
   legitimate traffic */
#define LEGIT_ALLOC_DECAY 0.9
#define MONITOR_ALLOC_DECAY 0.9
#define ALLOC_GROWTH 1

enum relation_t
{
  UNDEFINED,
  CHILD,
  PARENT
};

/**
 * Current estimated size: 8 bytes 
 */
struct per_victim
{
  unsigned int vaddr;       /* IP addr of victim */
  int bw;                   /* Bandwidth maximum for traffic to that victim */
  int child_count;          /* Count of the number of children */
  int legit_alloc;          /* Allocation of bandwidth to set aside
			       for legitimate traffic */
  int monitor_alloc;        /* As above, for monitored traffic */

  /* This can't be per peer, but it is per victim.  So this should
     eventually become an array with one element per victim.  */
  unsigned int unstamp_pkt; /* Count of unstamped packets */
};

/** 
 * Container for variables that are only relevant to a particular
 * victim (= relevant to a particular DDoS attack) and a particular
 * peer.  We will eventually have an array of these to handle multiple
 * concurrent attacks.
 *
 * Current estimated size: 12 bytes 
 */
struct per_peer_per_victim
{
  /* This entry determines bandwidth as well.  For children, it is what
   * allotment we have assigned to them. */
  int bw;

  int relation;             /* one of the enumerated relationships above */

  unsigned int leg_pkt_rcvd;   /* Count of legit packets dest. for victim */
  unsigned int mon_pkt_rcvd;   /* Count of monitored packets */
  unsigned int leg_bytes_rcvd; /* Count of legit bytes dest. for victim */
  unsigned int mon_bytes_rcvd; /* Count of monitored bytes */
};

/**
 * Poorly named, this structure contains all variables that are
 * relevant to a particular peer.
 *
 * Estimated size: 32+12=44 bytes 
 */
struct stampdev
{
  unsigned int peer;    /* IP address of peer */

  int legit;            /* Stamp used by peer to mark packets as legitimate */
  int monitor;          /* Stamp for monitored packets */

  /* Will eventually be an array of these */
  struct per_peer_per_victim pppv; /* est. 12 bytes */

  /**
   * victim notifier, only used for application to tell defcom kernel
   * module the address of a (new) DDoS attack victim.  Doesn't really
   * belong in this data structure and should be somehow placed /
   * handled elsewhere 
   */
  unsigned int victim;
};

struct score_t
{
  int good_pkts_sent;
  int bad_pkts_sent;
  int pkts_rcvd;

  int good_bytes_sent;
  int bad_bytes_sent;
  int bytes_rcvd;

  int legit_pkts_sent;
  int monitor_pkts_sent;
  int unstamp_pkts_sent;

  int legit_bytes_sent;
  int monitor_bytes_sent;
  int unstamp_bytes_sent;

  /* These are totals for all peers, rather than individual counts for
     each peer */
  int legit_bytes_rcvd;
  int monitor_bytes_rcvd;
};

struct childs
{
  /* Est. size: 8 bytes */
  struct per_victim victims; /* Eventually becomes an array */

  int count;                /* Number of defined peers, <= MAX_NEIGHBORS */
  struct stampdev peers[MAX_NEIGHBORS]; /* Est. size: */
  struct score_t score;

  /**
   * True if this defense node is a classifier DN, a.k.a. colocated
   * with D-WARD
   */
  int classifier; 
};

#endif
