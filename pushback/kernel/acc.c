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
#define K 2	          //time period for checking high drop rate
#define T_refresh 5   //time preiod for reviewing the limit imposed on aggrs
#define MaxSessions 3 //max # of aggrs that can be limited in one refresh
#define Link_BW 10    //the set link bandwidth
//the previous parameters have values defined in appendix C of paper 1

#define MaxClustSize 10   //the max number of aggregates in Clusters (optional)
#define MaxListOldSize 10 //also optional for max size of List_old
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

Aggregate Clusters[MaxClustSize];   //this list of aggregates must be specified
Aggregate List_old[MaxListOldSize]; //list of already rate limited aggregates
Aggregate RateLimit[MaxRateLimit];  //this list contains the limited aggregates

int ClustersSize = 0;  //the number of entries in the Clusters list to be set
int List_old_size = 0; //the number of entires in the List_old list
int RateLimitSize = 0;

double oldLimit = 0;       //attains the value of the previous L value
double R_estimate = 20;    //this arrival rate estimate must be specified
double R_target = Link_BW/(1 - P_target); //target drop rate
unsigned int total_drops;  //this value contains total # of drops in session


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
 * This function will add an Aggregate to the list of rate limited
 * aggregates upon request via pushback request
 **/
void addaggregate(struct Aggregate agg){
  
  RateLimit[RateLimitSize].prefix = agg.prefix;
  RateLimit[RateLimitSize].prefix_size = agg.prefix_size;
  RateLimit[RateLimitSize].agg_arr = agg.agg_arr;
  RateLimit[RateLimitSize].count = agg.count;
  RateLimit[RateLimitSize].limit = agg.limit;
  RateLimitSize++;

}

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
