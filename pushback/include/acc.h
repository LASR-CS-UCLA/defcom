#ifndef __ACC_H
#define __ACC_H

#define ACCDEV_MAJOR 152
#define ACCREAD_DEV_MAJOR  153

/* Defines message types from application to kernel */
#define	DIO_PUSHBACKID	     0 //simulate drop log read, Identify Aggs
#define DIO_PUSHBACKHDP      1 //HI_DROP_PROP
#define DIO_PUSHBACKAP       2 //ALWAYS_PROP
#define DIO_PUSHBACKDP       3 //DUMMY_PROP
#define DIO_PUSHBACKADD      4 //add aggregates direct to RateLimit list
#define DIO_PUSHBACKTIMER    5 //check refresh
#define MAXAGGLISTSIZE       20//max aggregate list number
#define MAXNEIGHBORS         3 //max number of neighboring routers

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
 * A structure that stores IPs of neighboring routers that forward traffic to
 * this router. The number of neighbors in the array is stored in size.
 **/
struct Neighbors{
  struct in_addr MY_IP;
  struct in_addr neighbors[MAXNEIGHBORS];
  int size; //the number of neighbors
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
  double limit;        //holds the rate limit (if any) of aggregate
  int time_in_list;    //holds time that aggregate has been rate limited
};

/**
 * An aggregate structure that contains an array of Aggregates and the count;
 **/
struct AggList{
  int size; //the number of Aggregates in the array
  struct Aggregate agg[MAXAGGLISTSIZE];
};

//external function declarations
extern void identify_aggregate(struct AggList *);
extern void refresh(struct AggList *);
extern void HighDropProp(struct AggList *);
extern void AlwaysProp(struct AggList *);
extern void addaggregate(struct AggList *);

#endif
