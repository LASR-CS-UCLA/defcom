#ifndef __SNIFF_H
#define __SNIFF_H

struct sniff {
  int* good;	
  int* bad;
  int* rec;
};


/* Major device number */
#define SNIFF_MAJOR 147

#endif
