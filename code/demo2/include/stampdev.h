#ifndef __STAMPDEV_H
#define __STAMPDEV_H

#define	DIO_SETPEERMARK	     0
#define	DIO_SETMYMARK	     1
#define DIO_CHILD_DISCOVERED 2
#define DIO_SETVICTIM        3
#define DIO_READ             4

#define MAX_NEIGHBORS 4

struct stampdev {
  unsigned int peer;
  int legit;
  int monitor;
  int child; /* boolean */

  /* victim notifier */
  unsigned int victim;

};

struct childs
{
  int count;
  struct stampdev peers[MAX_NEIGHBORS];
};

/* Major device number */
#define STAMPDEV_MAJOR 148
#define DEFCOMC_MAJOR  149
#endif
