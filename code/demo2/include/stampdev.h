#ifndef __STAMPDEV_H
#define __STAMPDEV_H

#define	DIO_SETPEERMARK	     0
#define	DIO_SETMYMARK	     1
#define DIO_CHILD_DISCOVERED 2

#define MAX_NEIGHBORS 4

struct stampdev {
	unsigned int peer;
	int legit;
        int monitor;
};

struct peer_info
{
  unsigned int peer;
  int child; /* boolean */
};

struct childs
{
  struct peer_info peers[MAX_NEIGHBORS];
};

/* Major device number */
#define STAMPDEV_MAJOR 148
#define DEFCOMC_MAJOR  149
#endif
