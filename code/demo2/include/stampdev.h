#ifndef __STAMPDEV_H
#define __STAMPDEV_H

/* Major device number */
#define STAMPDEV_MAJOR 147
#define DEFCOMC_MAJOR  146

#define	DIO_SETPEERMARK	     0
#define	DIO_SETMYMARK	     1
#define DIO_CHILD_DISCOVERED 2
#define DIO_SETVICTIM        3
#define DIO_READ             4

/* Stamps DWARD uses to communicate with DefCOM */
#define DWARD_LEGIT   123
#define DWARD_MONITOR 321

#define MAX_NEIGHBORS 4
#define GUI_ADDR "131.179.192.158"

struct stampdev
{
  unsigned int peer;    /* IP address of peer */

  int legit;            /* Stamp used by peer to mark packets as legitimate */
  int monitor;          /* Stamp for monitored packets */

  int child;            /* boolean, is this peer neighbor a child of mine? */
  int parent;           /* boolean, is this peer neighbor my parent? */

  unsigned int leg_pkt; /* Count of legitimate packets */
  unsigned int mon_pkt; /* Count of monitored packets */

  /* victim notifier, only used for application to tell defcom kernel
     module the address of a DDoS attack victim */
  unsigned int victim;
};

struct childs
{
  int count;                /* Number of defined peers, <= MAX_NEIGHBORS */
  unsigned int unstamp_pkt; /* Count of unstamped packets */
  struct stampdev peers[MAX_NEIGHBORS];
};

#endif
