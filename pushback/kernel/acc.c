/* System includes */
#include <linux/time.h>
#include <linux/config.h>  
#include <linux/malloc.h> 
#include <linux/vmalloc.h> 
#include <linux/mm.h> 
#include <linux/module.h>
#include <linux/kernel.h>
#include <asm/types.h> 
#include <linux/stddef.h> 
#include <linux/types.h> 
#include <linux/netfilter.h> 
#include <linux/netfilter_ipv4.h> 
#include <linux/skbuff.h> 
#include <linux/in.h> 
#include <linux/ip.h> 
#include <net/ip.h>
#include <net/checksum.h>
#include <linux/tcp.h> 
#include <linux/udp.h> 
#include <linux/icmp.h> 
#include <linux/netdevice.h> 
#include <linux/if_ether.h> 
#include <sys/syscall.h>  
#include <linux/sched.h>
#include <linux/timer.h>
#include <linux/types.h> 
#include <linux/netfilter.h> 
#include <linux/netfilter_ipv4.h> 
#include <linux/skbuff.h>
#include <linux/unistd.h>
#include <asm/semaphore.h>
#include <endian.h>
#include <unistd.h>
#include <linux/devfs_fs_kernel.h>

#include "constants.h"
#include "stampdev.h"

/* System Parameters */
#define P_target .05  //target ambient drop rate at output queue
#define K 2	      //time period for checking high drop rate
#define T_refresh 5   //time preiod for reviewing the limit imposed on aggrs
#define MaxSessions 3 //max # of aggrs that can be limited in one refresh
#define Link_BW 10    //the set link bandwidth
//the previous parameters have values defined in appendix C of paper 1

#define MaxListOldSize 20 //optional for max size of List_old
#define MaxRateLimit 20   //Max number of rate limited aggregates
//must be greater than or equal to MaxSessions

/* Command line initialization parameter */
#if LINUX_VERSION_CODE >= KERNEL_VERSION(2,2,0)
MODULE_PARM(my_legit, "i");
MODULE_PARM(dward, "i");
MODULE_PARM(alloc_decay, "i");
MODULE_PARM(snort, "i");
/*
MODULE_PARM(LOCAL_ADDRESS, "s");
MODULE_PARM(LOCAL_MASK, "s");
*/
#endif

extern struct file_operations stampdev_fops;
extern struct file_operations defcomcdev_fops;

Aggregate List_old[MaxListOldSize]; //list of already rate limited aggregates
Aggregate RateLimit[MaxRateLimit];  //this list contains the limited aggregates

int List_old_size = 0; //the number of entires in the List_old list
int RateLimitSize = 0;

double oldLimit = 0;       //attains the value of the previous L value
double R_estimate = 20;    //this arrival rate estimate must be specified
double R_target = Link_BW/(1 - P_target); //target drop rate
int total_drops;           //this value contains total # of drops in session


/**
 * Filtering function, called whenever a packet is sent out
 **/
static unsigned int nf_packet_out(unsigned int hook, struct sk_buff **pskb,
				  const struct net_device *indev, 
				  const struct net_device *outdev, 
				  int (*okfn)(struct sk_buff *)) 
{ 
  struct iphdr *iph;

  iph = (*pskb)->nh.iph;
  /* We need to restamp with legit/monitored depending up */
  iph->check = 0;

  /* if a packet originates from this host, stamp it legit */
  if (g_peers.victims.vaddr != 0 && iph->daddr == g_peers.victims.vaddr 
      && iph->id == 0)
    iph->id = my_legit;

  iph->check = ip_fast_csum((unsigned char *)iph, iph->ihl);

  /* If inline_snort is running on this machine and we wish to run all
     packets through this advanced packet filter, queue the packets to
     a user-level queue */
  if (snort)
    return NF_QUEUE;
  /* Otherwise, forward the packet */
  else
    return NF_ACCEPT;
}

/**
 *  Filtering function, called whenever a packet is intercepted 
 **/
static unsigned int nf_packet_in(unsigned int hook, struct sk_buff **pskb,
				 const struct net_device *indev, 
				 const struct net_device *outdev, 
				 int (*okfn)(struct sk_buff *)) 
{ 
  struct iphdr *iph;
  int i;
  int returnval = NF_ACCEPT;  
  int pkt_size;
  unsigned int mask;

  iph = (*pskb)->nh.iph;
  incoming_stamp=iph->id;
  pkt_size = ntohs(iph->tot_len);
  /*
  printk("Got packet stamp: %d", incoming_stamp);
  */
  for(i=0; i<List_old_size; i++)
    {
      //Implementing the Enqueue function from Pushback Paper
      //check if dest addr in packet header matches any of the
      //aggregate prefixes in List_old
      mask = (2^List_old[i].prefix_size)-1;
      mask = mask << 32-List_old[i].prefix_size;
      if (List_old[i].prefix == (iph->daddr & mask))
	{
	  printk("Packet with daddr %u matches prefix %u\n",
		 iph->daddr, List_old[i].prefix); 
	}
    }
  return 0;
}

static unsigned int nf_packet_passing(unsigned int hook, struct sk_buff **pskb,
				      const struct net_device *indev, 
				      const struct net_device *outdev, 
				      int (*okfn)(struct sk_buff *)) 
{ 
  if (nf_packet_in(hook, pskb, indev, outdev, okfn) == NF_DROP)
    return NF_DROP;
  return nf_packet_out(hook, pskb, indev, outdev, okfn);
}

/**
 * This function will add an Aggregate to RateLimit
 * upon request via pushback message
 **/
void addaggregate(struct AggList agg){

  int i; //used for counting
  
  i = RateLimitSize; //add aggregates to end of RateLimit list 
  while( i < RateLimitSize + agg.size && RateLimitSize < MaxRateLimit ){

    RateLimit[i].prefix = agg.agg.prefix;
    RateLimit[i].prefix_size = agg.agg.prefix_size;
    RateLimit[i].agg_arr = agg.agg.agg_arr;
    RateLimit[i].count = agg.agg.count;
    RateLimit[i].limit = agg.agg.limit;
    RateLimitSize++;
    i++;

  }//end for

}

/**
 * This function will calculate the rate limit needed to restore the drop
 * rate to its ambient level at the output queue. It will receive an AggList
 * from pushback.c in the application layer. It will then add the agg_arr 
 * variables to each element in Clusters.agg.
 **/
void identify_aggregate(struct AggList Clusters){
 
  int i,              //used for counting in for and while loops
    done = 0,         //used to exit loop
    sum_rate = 0;     //used to total arrival rates of aggrs
  double R_excess,    //will hold value of excess arrival rate
    L;	              //will hold rate limit for an aggregate

  //total up number of drops
  for(i = 0; i < Clusters.size; i++) total_drops += Clusters.agg[i].count;
  
  for(i = 0; i < Clusters.size; i++) //will set the agg_arr for aggrs
    Clusters.agg[i].agg_arr =
      R_estimate * (Clusters.agg[i].count/total_drops);

  R_excess = R_estimate - R_target; //define excess arrival rate
  printk("R_excess: %f\n", R_excess); 

  i = 0;
  while(done == 0 && i < Clusters.size){ //will determine rate limit L

    sum_rate += Clusters.agg[i].agg_arr;
    L = (sum_rate - R_excess) / (i + 1); //calculate rate limit
    //verifies constraint 1, that L < i+1th aggregate arrival rate

    if(i < (Clusters.size - 1) && L >= Clusters.agg[i+1].aggr_arr){

      done = 1;
      break;

    }//end if
    else{

      if(i >= MaxSessions - 1) break; //if we hit the max
      //constraint 2 verified
      else i++;

    }//end else

  }//end while

  //printk("L: %f\n", L);

  limit(Clusters.agg, Clusters.size, L); //call the limit function

}//end identify_aggregate function

/**
 * This function takes a list of aggregates and a new Limit to be applied
 * and checks for matches (which are eliminated) in the currently rate-limited
 * aggregates list. A finalized list is then achieved and filters are created
 * to limit the aggregates.
 *
 * @param List_new new list of aggregates from most recent session
 * @param List_new_size the number of aggregates in List_new[]
 * @param L new limit to be applied to aggregates from most recent session
 **/
void limit(Aggregated List_new[], int List_new_size, double L){

  int i, j,    //used for counting in for and while loops
    match = 0; //used for finding matches between List_new and old

  Aggregate temp[List_old_size+List_new_size]; //will hold union of lists
  int temp_size;                        //size of temp array
  Aggregate t;				//a temp variable used for swapping

  for(i = 0; i < List_new_size; i++){

    j = 0;
    match = 0;
    while(j < List_old_size && match == 0){

      //if an entry in List_new matches an entry in List_old
      if(List_new[i].prefix == List_old[j].prefix){
	
	//printk("Match %d %d\n", List_new[i].prefix, List_old[j].prefix);
	
	List_new_size--; //decrement size of List_new
	
	//remove entry i in List_new and replace it with last element
	List_new[i].prefix = List_new[List_new_size].prefix;
	List_new[i].prefix_size = List_new[List_new_size].prefix_size;
	List_new[i].agg_arr = List_new[List_new_size].agg-arr;
	List_new[i].count = List_new[List_new_size].count;
	
	//evaluate and reset limit
	List_old[j].limit = min(oldLimit, L);//set List_old limit to min
	match = 1;
	i--; //decrement i to have for loop check new ith element
	
      }//end if

      j++;

    }//end while

  }//end for

  //Union List_new and List_old into temp 
  temp_size = List_old_size + List_new_size;
  for(i = 0; i < temp_size; i++){
    
    if(i < List_old_size){ //copy List_old into temp first
      
      temp[i].prefix = List_old[i].prefix;
      temp[i].prefix_size = List_old[i].prefix_size;
      temp[i].agg_arr = List_old[i].agg_arr;
      temp[i].count = List_old[i].count;
      temp[i].limit = List_old[i].limit;
      
    }//end if
    else { //then copy List_new into temp
      
      temp[i].prefix = List_new[i-List_old_size].prefix;
      temp[i].prefix_size = List_new[i-List_old_size].prefix_size;
      temp[i].agg_arr = List_new[i-List_old_size].agg_arr;
      temp[i].count = List_new[i-List_old_size].count;
      temp[i].limit = List_new[i-List_old_size].limit;
      
    }//end else
    
  }//end for
  
  //Insertion sort temp by agg_arr
  for(i = temp_size-1; i > 0; i--){
    /**
     * if i-1th element > ith element, swap them
     * this is a preliminary sort that moves smallest
     * element to the first spot in temp
     **/
    if(temp[i-1].agg_arr > temp[i].agg_arr){

      t.prefix = temp[i-1].prefix;
      t.prefix_size = temp[i-1].prefix_size;
      t.agg_arr = temp[i-1].agg_arr;
      t.count = temp[i-1].count;
      t.limit = temp[i-1].limit;
      temp[i-1].prefix = temp[i].prefix;
      temp[i-1].prefix_size = temp[i].prefix_size;
      temp[i-1].agg_arr = temp[i].agg_arr;
      temp[i-1].count = temp[i].count;
      temp[i-1].limit = temp[i].limit;
      temp[i].prefix = t.prefix;
      temp[i].prefix_size = t.prefix_size;
      temp[i].agg_arr = t.agg_arr;
      temp[i].count = t.count;
      temp[i].limit = t.limit; 
      
    }//end if

  }//end for
  //then go through and sort remaining elements
  for(i = 2; i < temp_size; i++){

    j = i;
    t.prefix = temp[i].prefix;
    t.prefix_size = temp[i].prefix_size;
    t.agg_arr = temp[i].agg_arr;
    t.count = temp[i].count;
    t.limit = temp[i].limit;
    while(t.agg_arr < temp[j-1].agg_arr){
      
      temp[j].prefix = temp[j-1].prefix;
      temp[j].prefix_size = temp[j-1].prefix_size;
      temp[j].agg_arr = temp[j-1].agg_arr;
      temp[j].count = temp[j-1].count;
      temp[j].limit = temp[j-1].limit;
      j--;
      
    }//end while
    temp[j].prefix = t.prefix;
    temp[j].prefix_size = t.prefix_size;
    temp[j].agg_arr = t.agg_arr;
    temp[j].count = t.count;
    temp[j].limit = t.limit; 

  }//end for

  /*
   * Choose the top MaxSessions or temp_size aggregates
   * from temp and store them in List_old. List_old will 
   * then have all aggregates to rate limit for the next
   * session.
   */
  i = 0;
  while(i < MaxSessions && i < temp_size){
    //go till i equals min of MaxSessions and temp_size
    
    List_old[i].prefix = temp[temp_size-1-i].prefix;
    List_old[i].prefix_size = temp[temp_size-1-i].prefix_size;
    List_old[i].agg_arr = temp[temp_size-1-i].agg_arr;
    List_old[i].count = temp[temp_size-1-i].count;
    List_old[i].limit = temp[temp_size-1-i].limit;
    i++;
	
  }//end while

  //set List_old's size to min of MaxSessions and temp_size
  if(MaxSessions < temp_size) List_old_size = MaxSessions;
  else List_old_size = temp_size;

  //Set up new aggregate filters/virtual queues with new limit.
  for(i = 0; i < List_old_size; i++)
    //if ith element's limit is 0, then reset it to L.
    if(List_old[i].limit == 0) List_old[i].limit = L;

  //release old aggregates that were not picked after some time
  

}//end limit function


/**
 * returns the minimum of two double values
 *
 * @param a double value to be compared
 * @param b double value to be compared
 **/
double min(double a, double b){ 

  if(a <= b) return a;
  else return b;

}//end min function

/* Restore function, called when a module is unloaded */
void cleanup_module()
{
  devfs_unregister_chrdev(STAMPDEV_MAJOR, "stamp");
  devfs_unregister_chrdev(DEFCOMC_MAJOR, "defcomc");
  nf_unregister_hook(&forward_chain); 
  /*
  nf_unregister_hook(&output_chain); 
  nf_unregister_hook(&input_chain); 
  */
}
