#ifndef __ACC_H
#define __ACC_H

#define ACCDEV_MAJOR 152
#define ACCREAD_DEV_MAJOR  153

/* Defines message types from application to kernel */
#define	DIO_PUSHBACKADD	     0
#define DIO_PUSHBACKTIMER    5
#define MAXAGGLISTSIZE       20

/* System Parameters */
#define P_TARGET .05  //target ambient drop rate at output queue
#define K 2	      //time period for checking high drop rate
#define T_REFRESH DIO_PUSHBACKTIMER
                      //time period for reviewing the limit imposed on aggrs
#define MAXSESSIONS 3 //max # of aggrs that can be limited in one refresh
#define LINK_BW 10    //the set link bandwidth
//the previous parameters have values defined in appendix C of paper 1

#define MAXRATELIMIT MAXAGGLISTSIZE
//must be greater than or equal to MaxSessions

/**
 * Pushback structure that contains necessary information for defining
 * and rate-limiting an aggregate.
 **/


struct Aggregate{      //structure defines important components of aggregates
  unsigned int prefix; //holds prefix of aggregate
  int prefix_size;     //valid range 0 - 32
  double agg_arr;      //holds arrival rate estimate of aggregate
  int count;           //holds number of dropped packets for each aggregate
  double limit;        //holds the rate limit (if any) of aggregate
  int time_in_list;    //holds time that aggregate has been rate limited
};


struct AggList{
  int size;
  struct Aggregate agg[MAXAGGLISTSIZE];
};

extern void identify_aggregate(struct AggList *);
extern void refresh();

#endif
