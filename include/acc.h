#ifndef __ACC_H
#define __ACC_H

/* Defines message types from application to kernel */
#define	DIO_PUSHBACKADD	     0
#define MAXAGGLISTSIZE       20
enum relation_t
{
  UNDEFINED,
  CHILD,
  PARENT
};

/**
 * Pushback structure that contains necessary information for defining
 * and rate-limiting an aggregate.
 **/
struct Aggregate{      //structure defines important components of aggregates
  unsigned int prefix; //holds prefix of aggregate
  int prefix_size;     //valid range 0 - 32
  double agg_arr;      //holds arrival rate estimate of aggregate
  int count;           //holds number of dropped packets for each aggregate
  double limit = 0;    //holds the rate limit (if any) of aggregate
};

struct AggList{
  int size;
  struct Aggregate agg[MAXAGGLISTSIZE];
};

#endif
