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

#include "acc.h"


/* Command line initialization parameter */
#if LINUX_VERSION_CODE >= KERNEL_VERSION(2,2,0)
/*
MODULE_PARM(LOCAL_ADDRESS, "s");
MODULE_PARM(LOCAL_MASK, "s");
*/
#endif

extern struct file_operations accdev_fops; //********should these be changed?
//extern struct file_operations accread_dev_fops;

struct AggList RateLimit;  //this list contains the limited aggregates
struct AggList pshreq;     //this will hold a list of aggs to be propagated

double R_estimate = 20.0;    //this arrival rate estimate must be specified
double R_target = LINK_BW/(1 - P_TARGET); //target drop rate
int total_drops;           //this value contains total # of drops in session
double LowerBound;        //hold arrival rate of largest non rate limited agg

/**
 * This function will copy the RateLimit pointer to agg and return
 * the agg pointer to the application function where the contents of
 * RateLimit can be viewed and checked.
 *
 * @param AggList* HighDropProp
 **/
void HighDropProp(struct AggList* app_agg){

  printk("HDP called\n");
  //copy RateLimit into application memory
  copy_to_user((void *)app_agg, (const void*) &RateLimit, 
	       sizeof(struct AggList));
 
}//end HighDropProp


/**
 * returns the minimum of two double values
 *
 * @param a double value to be compared
 * @param b double value to be compared
 **/
double minimum(double a, double b){ 

  printk("minimum called. a: %f  b: %f\n", a, b);
  if(a <= b) return a;
  else return b;

}//end min function


/**
 * This function will be called every T_REFRESH seconds by the application
 * and will proceed to reevaluate the rate limited aggregates and determine
 * if they should be removed from the RateLimit list or not.  If they are not
 * removed, then the L is updated and time_in_list is incremented by T_REFRESH
 */
void refresh(struct AggList* app_agg){
  double Limit_total = 0, Arrival_total = 0, R_in, R_excess;
  double L;
  int i;

  printk("refresh called\n");
  
  //calculate total limit and arrival rates
  for(i = 0; i < RateLimit.size; i++){

    Limit_total = Limit_total + RateLimit.agg[i].limit;
    Arrival_total = Arrival_total + RateLimit.agg[i].agg_arr;

  }
  
  R_in = R_estimate - Limit_total + Arrival_total;
  R_excess = R_in - R_target;
  printk("R_in: %f\nR_excess: %f\n", R_in, R_excess);

  L = (Arrival_total - R_excess)/RateLimit.size;
  if(L < LowerBound) L = LowerBound;
  printk("New L value: %f\n", L);

  pshreq.size = 0;

  for(i = 0; i < RateLimit.size; i++){
    
    if(RateLimit.agg[i].agg_arr < L && //is the arrival rate less than L?
       RateLimit.agg[i].time_in_list > 2*T_REFRESH){//has the aggregate been
                                                    //in the list a while?
      RateLimit.size--; //decrement size of RateLimit
      printk("Removing prefix %u from list\n", RateLimit.agg[i].prefix);

      //remove entry i in RateLimit and replace it with last element
      RateLimit.agg[i].prefix = RateLimit.agg[RateLimit.size].prefix;
      RateLimit.agg[i].prefix_size = RateLimit.agg[RateLimit.size].prefix_size;
      RateLimit.agg[i].agg_arr = RateLimit.agg[RateLimit.size].agg_arr;
      RateLimit.agg[i].count = RateLimit.agg[RateLimit.size].count;
      RateLimit.agg[i].limit = RateLimit.agg[RateLimit.size].limit;
      RateLimit.agg[i].time_in_list = 
	RateLimit.agg[RateLimit.size].time_in_list;
      
      i--; //decrement i to have for loop check new ith element
      L += (L - RateLimit.agg[i].agg_arr)/RateLimit.size; //recalculate L
      
    }//end if
    
    else{
      
      //not sure what this does, got it from the pushback pseudocode
      RateLimit.agg[i].limit = (L < 10 * RateLimit.agg[i].limit)?
	L: (L + RateLimit.agg[i].limit)/2; 
      RateLimit.agg[i].time_in_list += T_REFRESH;
      printk("Aggregate %u still in list with new limit %f\n", 
	     RateLimit.agg[i].prefix, RateLimit.agg[i].limit);
      
      //if this aggregate has been in the list over 2 Refreshes
      if(RateLimit.agg[i].time_in_list > 2*T_REFRESH){
	
	//copy the aggregate to the pushback request agglist we will return
	printk("adding prefix: %u to pshreq\n", RateLimit.agg[i].prefix);
	pshreq.agg[pshreq.size].prefix = RateLimit.agg[i].prefix;
	pshreq.agg[pshreq.size].prefix_size = RateLimit.agg[i].prefix_size;
	pshreq.agg[pshreq.size].limit = RateLimit.agg[i].limit;
	pshreq.agg[pshreq.size].count = RateLimit.agg[i].count;
	pshreq.agg[pshreq.size].agg_arr = RateLimit.agg[i].agg_arr;
	pshreq.agg[pshreq.size].time_in_list = RateLimit.agg[i].time_in_list;
	pshreq.size++;

      }//end if 
      
    }//end else

  }//end for
  
  //copy pshreq into application memory
  copy_to_user((void *)app_agg, (const void*) &pshreq, 
	       sizeof(struct AggList));

}//end refresh function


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

  iph->check = ip_fast_csum((unsigned char *)iph, iph->ihl);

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
  pkt_size = ntohs(iph->tot_len);
  /*
  printk("Got packet stamp: %d", incoming_stamp);
  */
  for(i=0; i<RateLimit.size; i++)
    {
      //Implementing the Enqueue function from Pushback Paper
      //check if dest addr in packet header matches any of the
      //aggregate prefixes in List_old
      mask = (2^RateLimit.agg[i].prefix_size)-1;
      mask = mask << (32-RateLimit.agg[i].prefix_size);
      if (RateLimit.agg[i].prefix == (iph->daddr & mask))
	{
	  printk("Packet with daddr %u matches prefix %u\n",
		 iph->daddr, RateLimit.agg[i].prefix); 
	}
    }
  return returnval;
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
 * This function will add an Aggregate into RateLimit
 * upon request via pushback message
 * 
 * @param AggList agg a list of aggregates that will be added to RateLimit list
 **/
void addaggregate(struct AggList *agg){

  int j = 0, i = 0;             //used for keeping track of agg[j]

  /*
   * First check that the sum of agg.size and current RateLimit size is not 
   * greater than MAXRATELIMIT size. If so, print an error.
   * Then check that j is less than agg list size and RateLimitSize is less
   * than MAXRATELIMIT. While these hold, copy the jth element of agg to the
   * RateLimitSizeth element of RateLimit.
   */
  printk("add aggregate called.\n");
  if( agg->size + RateLimit.size > MAXRATELIMIT )

    printk("Unable to add of agg list to RateLimit. Too large.\n");   
  /*
   * if desired, some of the list can be added by removing the if and else
   * and setting agg->size = agg->size-(agg->size+RateLimit.size-MAXRATELIMIT)
   * but for the highest rate limits to be added, the list must be in order
   * from largest to smallest aggregates
   */

  else{

    while( (j < agg->size ) && (RateLimit.size < MAXRATELIMIT) ){
      
      for(i = 0; i < RateLimit.size; i++){ //checks to see if there is already
	                                   //a match in RateLimit
	if(RateLimit.agg[i].prefix == agg->agg[j].prefix)
	  
	  RateLimit.agg[i].limit = //if so, set the limit to the min of the 2
	    minimum(RateLimit.agg[i].limit, agg->agg[j].limit);
	else{

	  RateLimit.agg[RateLimit.size].prefix = agg->agg[j].prefix;
	  RateLimit.agg[RateLimit.size].prefix_size = agg->agg[j].prefix_size;
	  RateLimit.agg[RateLimit.size].agg_arr = agg->agg[j].agg_arr;
	  RateLimit.agg[RateLimit.size].count = agg->agg[j].count;
	  RateLimit.agg[RateLimit.size].limit = agg->agg[j].limit;
	  RateLimit.agg[RateLimit.size].time_in_list = 0;
	  printk("prefix %d %u added to RateLimit\n", j, 
		 RateLimit.agg[RateLimit.size].prefix);
	  RateLimit.size++;
	  j++;

	}//end else

      }//end for
      
    }//end while

  }//end else

}//end addaggregate function


/**
 * This function is called when a request to always propagate is received
 * from the application. The contents of the original request message received
 * are copied to an AggList and passed to the kernel here. These aggregates
 * are then added to the RateLimit list.
 *
 * @param AggList* agg An AggList with aggregates to add to RateLimit list
 **/
void AlwaysProp(struct AggList* agg){

  printk("AP called\n");
  addaggregate(agg);

}//end AlwaysProp


/**
 * This function takes a list of aggregates and a new Limit to be applied
 * and checks for matches (which are eliminated) in the currently rate-limited
 * aggregates list. A finalized list is then achieved and filters are created
 * to limit the aggregates.
 *
 * @param *List_new new list of aggregates from most recent session
 * @param List_new_size the number of aggregates in List_new[]
 * @param L new limit to be applied to aggregates from most recent session
 **/
void limit(struct Aggregate *List_new, int List_new_size, double L){

  int i, j,    //used for counting in for and while loops
    match = 0; //used for finding matches between List_new and RateLimit

  struct Aggregate temp[RateLimit.size+List_new_size]; //holds union of lists
  int temp_size;                        //size of temp array
  struct Aggregate t;			//a temp variable used for swapping

  printk("limit function called. L = %f\n", L);
  for(i = 0; i < List_new_size; i++){

    j = 0;
    match = 0;
    while(j < RateLimit.size && match == 0){

      //if an entry in List_new matches an entry in RateLimit
      if(List_new[i].prefix == RateLimit.agg[j].prefix){
	
	printk("Match %d %d\n", List_new[i].prefix, RateLimit.agg[j].prefix);
	
	List_new_size--; //decrement size of List_new
	
	//remove entry i in List_new and replace it with last element
	List_new[i].prefix = List_new[List_new_size].prefix;
	List_new[i].prefix_size = List_new[List_new_size].prefix_size;
	List_new[i].agg_arr = List_new[List_new_size].agg_arr;
	List_new[i].count = List_new[List_new_size].count;
	
	//evaluate and reset limit
	RateLimit.agg[j].limit = minimum(RateLimit.agg[j].limit, L);
	                                  //set List_old limit to min
	printk("New rate limit %f\n", RateLimit.agg[j].limit);
	match = 1;
	i--; //decrement i to have for loop check new ith element
	
      }//end if

      j++;

    }//end while

  }//end for

  //Union List_new and RateLimit into temp 
  temp_size = RateLimit.size + List_new_size;
  for(i = 0; i < temp_size; i++){
    
    if(i < RateLimit.size){ //copy RateLimit.agg into temp first
      
      temp[i].prefix = RateLimit.agg[i].prefix;
      temp[i].prefix_size = RateLimit.agg[i].prefix_size;
      temp[i].agg_arr = RateLimit.agg[i].agg_arr;
      temp[i].count = RateLimit.agg[i].count;
      temp[i].limit = RateLimit.agg[i].limit;
      temp[i].time_in_list = RateLimit.agg[i].time_in_list;
      
    }//end if
    else { //then copy List_new into temp
      
      temp[i].prefix = List_new[i-RateLimit.size].prefix;
      temp[i].prefix_size = List_new[i-RateLimit.size].prefix_size;
      temp[i].agg_arr = List_new[i-RateLimit.size].agg_arr;
      temp[i].count = List_new[i-RateLimit.size].count;
      temp[i].limit = List_new[i-RateLimit.size].limit;
      temp[i].time_in_list = 0;
      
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
      t.time_in_list = temp[i-1].time_in_list;
      temp[i-1].prefix = temp[i].prefix;
      temp[i-1].prefix_size = temp[i].prefix_size;
      temp[i-1].agg_arr = temp[i].agg_arr;
      temp[i-1].count = temp[i].count;
      temp[i-1].limit = temp[i].limit;
      temp[i-1].time_in_list = temp[i].time_in_list;
      temp[i].prefix = t.prefix;
      temp[i].prefix_size = t.prefix_size;
      temp[i].agg_arr = t.agg_arr;
      temp[i].count = t.count;
      temp[i].limit = t.limit; 
      temp[i].time_in_list = t.time_in_list;
      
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
    t.time_in_list = temp[i].time_in_list;

    while(t.agg_arr < temp[j-1].agg_arr){
      
      temp[j].prefix = temp[j-1].prefix;
      temp[j].prefix_size = temp[j-1].prefix_size;
      temp[j].agg_arr = temp[j-1].agg_arr;
      temp[j].count = temp[j-1].count;
      temp[j].limit = temp[j-1].limit;
      temp[j].time_in_list = temp[j-1].time_in_list;
      j--;
      
    }//end while
    temp[j].prefix = t.prefix;
    temp[j].prefix_size = t.prefix_size;
    temp[j].agg_arr = t.agg_arr;
    temp[j].count = t.count;
    temp[j].limit = t.limit;
    temp[j].time_in_list = t.time_in_list;

  }//end for

  /*
   * Choose the top MAXSESSIONS or temp_size aggregates
   * from temp and store them in RateLimit. RateLimit will 
   * then have all aggregates to rate limit for the next
   * session.
   */
  i = 0;
  j = (int) minimum((double) MAXSESSIONS, (double) temp_size);
  
  while(i < j){
    //go till i equals min of MAXSESSIONS and temp_size
    
    printk("RateLimit gets prefix %u from temp\n", temp[temp_size-1-i].prefix);
    RateLimit.agg[i].prefix = temp[temp_size-1-i].prefix;
    RateLimit.agg[i].prefix_size = temp[temp_size-1-i].prefix_size;
    RateLimit.agg[i].agg_arr = temp[temp_size-1-i].agg_arr;
    RateLimit.agg[i].count = temp[temp_size-1-i].count;
    RateLimit.agg[i].limit = temp[temp_size-1-i].limit;
    RateLimit.agg[i].time_in_list = temp[temp_size-1-i].time_in_list;
	   
    i++;
	
  }//end while
  
  //set Lower_bound
  if((temp_size-1-i) >= 0) LowerBound = temp[temp_size-1-i].agg_arr;
  printk("LowerBound = %f\n", LowerBound);

  //set RateLimit's size to min of MAXSESSIONS and temp_size
  if(MAXSESSIONS < temp_size) RateLimit.size = MAXSESSIONS;
  else RateLimit.size = temp_size;

  printk("RateLimit has size %d\n", RateLimit.size);

  printk("New List of rate limited aggregates:\n");
  //Set up new aggregate filters/virtual queues with new limit.
  for(i = 0; i < RateLimit.size; i++){

    //if ith element's limit is 0, then reset it to L.
    if(RateLimit.agg[i].limit == 0) RateLimit.agg[i].limit = L;
    printk("prefix: %u  limit: %f\n", RateLimit.agg[i].prefix, 
	     RateLimit.agg[i].limit);
  }//end for

  //release old aggregates that were not picked after some time
  //ADD THIS CODE IF DESIRED

}//end limit function


/**
 * This function will calculate the rate limit needed to restore the drop
 * rate to its ambient level at the output queue. It will receive an AggList
 * from pushback.c in the application layer. It will then add the agg_arr 
 * variables to each element in Clusters.agg.
 **/
void identify_aggregate(struct AggList *Clusters){
 
  int i,              //used for counting in for and while loops
    done = 0,         //used to exit loop
    sum_rate = 0;     //used to total arrival rates of aggrs
  double R_excess,    //will hold value of excess arrival rate
    L = 0;	              //will hold rate limit for an aggregate

  printk("identify aggregate called\n");
  //total up number of drops
  for(i = 0; i < Clusters->size; i++) total_drops += Clusters->agg[i].count;
  
  for(i = 0; i < Clusters->size; i++) //will set the agg_arr for aggrs
    Clusters->agg[i].agg_arr =
      R_estimate * (Clusters->agg[i].count/total_drops);

  R_excess = R_estimate - R_target; //define excess arrival rate
  printk("R_est: %f  R_tar: %f  R_excess: %f\n",
	 R_estimate, R_target, R_excess); 

  i = 0;
  while(done == 0 && i < Clusters->size){ //will determine rate limit L

    sum_rate += Clusters->agg[i].agg_arr;
    L = (sum_rate - R_excess) / (i + 1); //calculate rate limit
    //verifies constraint 1, that L < i+1th aggregate arrival rate

    if(i < (Clusters->size - 1) && L >= Clusters->agg[i+1].agg_arr){

      done = 1;
      break;

    }//end if
    else{

      if(i >= MAXSESSIONS - 1) break; //if we hit the max
      //constraint 2 verified
      else i++;

    }//end else

  }//end while

  printk("L: %f\n", L);

  limit((Clusters->agg), Clusters->size, L); //call the limit function

}//end identify_aggregate function


static struct nf_hook_ops forward_chain = { { NULL, NULL }, nf_packet_passing, PF_INET, NF_IP_FORWARD, 0 }; 

/* Initialization function, called when a module is loaded */
int init_module() 
{
  int i;

  LowerBound = 0;
  /****Initialize RateLimit AggList****/
  printk("initialize module.\n");
  RateLimit.size = 0;

  for(i = 0; i < MAXRATELIMIT; i++){

    RateLimit.agg[i].prefix = 0;
    RateLimit.agg[i].prefix_size = 0;
    RateLimit.agg[i].agg_arr = 0;  
    RateLimit.agg[i].count = 0;
    RateLimit.agg[i].limit = 0;
    RateLimit.agg[i].time_in_list = 0;

  }//end for

  
  /*
  nf_register_hook(&output_chain);  
  nf_register_hook(&input_chain);  
  */
  nf_register_hook(&forward_chain);  

  /* Open /dev/accdev device
   * This device is for the app to tell kernel current stamps for neighbors */
  if (devfs_register_chrdev (ACCDEV_MAJOR, "accdev", &accdev_fops)) {
    printk ("accdev: unable to get major %d\n", ACCDEV_MAJOR);
    return -EIO;
  }

  /* Open /dev/accread_dev device 
   * This device is for the application to read about discovered children */
  /* if (devfs_register_chrdev (ACCREAD_DEV_MAJOR, "accread_dev", 
			     &accread_dev_fops)) {
    printk ("accread_dev: unable to get major %d\n", ACCREAD_DEV_MAJOR);
    return -EIO;
  }
  */
  return 0;
}


/** Restore function, called when a module is unloaded **/
void cleanup_module()
{
  printk("cleaning up\n");
  devfs_unregister_chrdev(ACCDEV_MAJOR, "accdev");
  devfs_unregister_chrdev(ACCREAD_DEV_MAJOR, "accread_dev");
  nf_unregister_hook(&forward_chain); 
  /*
  nf_unregister_hook(&output_chain); 
  nf_unregister_hook(&input_chain); 
  */
}
