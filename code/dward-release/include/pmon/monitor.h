#ifndef __MONITOR_H
#define __MONITOR_H

#include "ID.h"
#include "constants.h"

/* This was needed for threaded implementation
   of the update steps, but later I realized that
   it is slower due to thread creation */
struct packet_data{
  unsigned int source;
  unsigned int destination;
  short sport;
  short dport;
  enum direction dir;
  int length;
};

void update_hashes(struct packet_data*);

/* Regular monitor functions */
void report_monitor(double, char*, int, char*, int, int, int);
int start_tcpdump(int,char**);

#endif
