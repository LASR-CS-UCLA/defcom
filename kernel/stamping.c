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

/* Command line initialization parameter */
#if LINUX_VERSION_CODE >= KERNEL_VERSION(2,2,0)
MODULE_PARM(my_legit, "i");
MODULE_PARM(dward, "i");
/*
MODULE_PARM(LOCAL_ADDRESS, "s");
MODULE_PARM(LOCAL_MASK, "s");
*/
#endif

/* stamps kernel module uses for this defense node, forwarding traffic */
int my_legit=255;
int my_monitor=128;
int dward=0; /* By default, do not assume DWARD is co-located */
/* int g_victim=0; Phaseout, use variable in g_peers */
int g_rate_limit=0;

unsigned int g_legit_src=1790620547; /* "131.179.186.106" */

/* Global table of peers and known stamps, known children */
struct childs g_peers;

extern struct file_operations stampdev_fops;
extern struct file_operations defcomcdev_fops;

/* Make 32-bit address from dotted notation */
__u32 addr(char* c)
{
  int i, temp = 0;
  __u32 address = 0;
  for(i=0;i<17;i++)
    {
      /* End of string */
      if (c[i] == 0)
	break;
      if (c[i]!='.')
	temp = temp*10 + (c[i]-'0');
      else
	{
	  if (temp < 256)
	    {
	      address = address * 256 + temp;
	      temp = 0;
	    }
	  else
	    return 0; 
	}
    }
  address = address * 256 + temp;
  return address;
}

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
  int incoming_stamp;
  int known=0; /* boolean for unstamped traffic */
  int i;
  int returnval = NF_ACCEPT;
  int pkt_size;

  iph = (*pskb)->nh.iph;
  incoming_stamp=iph->id;
  /*
  printk("Got packet stamp: %d", incoming_stamp);
  */
  if (dward)
    {
      if (incoming_stamp == DWARD_LEGIT)
	{
	  printk("Packets stamped legit by dward detected\n");
	  iph->id = my_legit;
	  known = 1;
	}
      else
	if (incoming_stamp == DWARD_MONITOR)
	  {
	    printk("Packets stamped monitor by dward detected\n");
	    iph->id = my_monitor;
	    known = 1;
	  }
    }
  if (!known)
    {
      for(i=0; i<g_peers.count; i++)
	{
	  if (g_peers.peers[i].legit == incoming_stamp)
	    {
	      /* printk("Legit stamp detected: %d\n", incoming_stamp); */
	      g_peers.peers[i].pppv.leg_pkt++;
	      /* restamp with our own stamp */
	      iph->id=my_legit;
	      /* if the dest of this packet is a DDoS victim */
	      if (iph->daddr == g_peers.victims.vaddr)
		/* This peer is a child of mine in this victim-rooted
		   traffic tree */
		g_peers.peers[i].pppv.relation = CHILD;
	      known = 1;
	      break;
	    }
	  if (g_peers.peers[i].monitor == incoming_stamp)
	    {
	      /* printk("Monitored stamp detected: %d\n", incoming_stamp); */
	      g_peers.peers[i].pppv.mon_pkt++;
	      /* restamp with our own stamp */
	      iph->id=my_monitor;
	      /* if the dest of this packet is a DDoS victim */
	      if (iph->daddr == g_peers.victims.vaddr)
		/* This peer is a child of mine in this victim-rooted
		   traffic tree */
		g_peers.peers[i].pppv.relation = CHILD;
	      known = 1;
	      break;
	    }
	} 
    }
  /* Unstamped packets are rate limited and stamped as monitored */
  if (!known)
    {
      /* printk("Unstamped traffic detected: %d\n", incoming_stamp); */
      g_peers.victims.unstamp_pkt++;
      /* Only rate-limit/stamp traffic part of victim-rooted traffic tree */
      /* Until alert generation propagates */
      if (g_peers.victims.vaddr != 0 && iph->daddr == g_peers.victims.vaddr)
	{
	  iph->id=my_monitor;
	  /* For this version we will *only* apply rate limits to
	     unstamped traffic.  This is a simple 50% drop. */
	  g_rate_limit = !g_rate_limit;
	  if (g_rate_limit)
	    {
	      returnval = NF_ACCEPT;
	    }
	}
    }

  /* Gather statistics on the efficacy of DefCOM */
  pkt_size = ntohs(iph->tot_len);

  /* Received packets are packets that originate from the victim */
  /*
  if (g_peers.victims.vaddr != 0 && iph->saddr == g_peers.victims.vaddr)
  */
  /* Demo Hack*/
  if (ntohl(iph->saddr) == addr(VICTIM_ADDR))
    {
      g_peers.score.pkts_rcvd++;
      g_peers.score.bytes_rcvd += pkt_size;
    }
  else if (returnval == NF_ACCEPT && iph->daddr == htonl(addr(VICTIM_ADDR)))
    {
      /* Jelena's traffic generation tool marks packets in their tos
	 field as "good" or "bad" for accounting purposes.  */
      if (iph->tos == BAD_PKT)
	{
	  g_peers.score.bad_pkts_sent++;
	  g_peers.score.bad_bytes_sent += pkt_size;
	}
      else /* Assume it is a good packet */
	{
	  g_peers.score.good_pkts_sent++;
	  g_peers.score.good_bytes_sent += pkt_size;
	}

      if (iph->id == my_monitor)
	{
	  g_peers.score.monitor_pkts_sent++;
	  g_peers.score.monitor_bytes_sent += pkt_size;
	}
      else if (iph->id == my_legit)
	{
	  g_peers.score.legit_pkts_sent++;
	  g_peers.score.legit_bytes_sent += pkt_size;
	}
      else
	{
	  printk("Unstamped packet\n");
	  g_peers.score.unstamp_pkts_sent++;
	  g_peers.score.unstamp_bytes_sent += pkt_size;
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


int setvictim(unsigned int victim, int bw)
{
  /*  printk("Setting victim IP to: %s\n", inet_ntoa (victim)); */
  printk("Setting victim IP to: %d\n", victim);
  g_peers.victims.vaddr = victim;
  g_peers.victims.bw = bw;
  return 0;
}

/**
 * Change current stamp in list of peers for particular peer
 * 
 * @param peer IP address of the peer for whom to change current stamps
 * @param legit New legitimate stamp for that peer
 * @param monitor New monitored stamp for that peer
 **/
int setpeerstamp(__u32 peer, int legit, int monitor)
{
  int found=0;
  int i;
  printk("setpeerstamp(peer=%d legit=%d monitor=%d)\n", 
	 peer, legit, monitor);
  for(i=0; (i<g_peers.count); i++)
    {
      if (g_peers.peers[i].peer == peer)
	{
	  g_peers.peers[i].legit = legit;
	  g_peers.peers[i].monitor = monitor;
	  found=1;
	  break;
	}
    }
  if (!found && peer != 0 && g_peers.count < MAX_NEIGHBORS)
    {
      g_peers.peers[g_peers.count].peer = peer;
      g_peers.peers[g_peers.count].monitor = monitor;
      g_peers.peers[g_peers.count].legit = legit;
      g_peers.count++;
      printk("Adding new peer to table.  Count=%d\n", g_peers.count);
    }

  return 1;
}

int setmystamp(int legit, int monitor)
{
  my_legit=legit;
  my_monitor=monitor;
  printk("Setting my stamps to legit: %d monitor: %d\n",
	 my_legit, my_monitor); 
  return 0;
}

/** 
 * About once per second, the application calls this function.  This
 * copies a large data structure stored in the kernel up to the
 * application where it can be logged to a file.
 *
 * We also recalculate bandwidth limitations here, and reset packet
 * statistics, generally to zero, to resume counting.
 **/
int get_info(struct childs *app_g_peers)
{
  int i;
  int child_bw;

  printk("Handling app call to get_info()\n");
  /* Count the number of peers here */
  g_peers.victims.child_count=0;
  for (i=0; i<g_peers.count; i++)
    {
      if (g_peers.peers[i].pppv.relation == CHILD)
	g_peers.victims.child_count++;
    }

  /* Determine bandwidth allocations for each peer here */
  if (g_peers.victims.child_count > 0)
    {
      child_bw = g_peers.victims.bw / g_peers.victims.child_count;
      for (i=0; i<g_peers.count; i++)
	{
	  if (g_peers.peers[i].pppv.relation == CHILD)
	    g_peers.peers[i].pppv.bw = child_bw;
	}
    }
  copy_to_user((void *)app_g_peers, (const void*) &g_peers, 
	       sizeof(struct childs));

  /* Reset packet statistics */
  g_peers.score.good_pkts_sent = 0;
  g_peers.score.bad_pkts_sent = 0;
  g_peers.score.pkts_rcvd = 0;

  g_peers.score.good_bytes_sent = 0;
  g_peers.score.bad_bytes_sent = 0;
  g_peers.score.bytes_rcvd = 0;

  g_peers.score.legit_pkts_sent = 0;
  g_peers.score.monitor_pkts_sent = 0;
  g_peers.score.unstamp_pkts_sent = 0;

  g_peers.score.legit_bytes_sent = 0;
  g_peers.score.monitor_bytes_sent = 0;
  g_peers.score.unstamp_bytes_sent = 0;

  g_peers.victims.unstamp_pkt = 0;
  for (i=0; i<g_peers.count; i++)
    {
      g_peers.peers[i].pppv.mon_pkt = 0;
      g_peers.peers[i].pppv.leg_pkt = 0;
    }
  return 0;
}


static struct nf_hook_ops forward_chain = { { NULL, NULL }, nf_packet_passing, PF_INET, NF_IP_FORWARD, 0 }; 

/*
static struct nf_hook_ops input_chain = { { NULL, NULL }, nf_packet_in, PF_INET, NF_IP_LOCAL_IN, 0 }; 

static struct nf_hook_ops output_chain = { { NULL, NULL }, nf_packet_out, PF_INET, NF_IP_LOCAL_OUT, 0 }; 
*/

/* Initialization function, called when a module is loaded */
int init_module()
{
  int i;
  /* Initialize data structures */
  g_peers.count = 0;
  g_peers.classifier = dward; /* Module load command-line parameter */

  g_peers.victims.vaddr = 0;
  g_peers.victims.bw = 0;
  g_peers.victims.unstamp_pkt = 0;

  g_peers.score.good_pkts_sent = 0;
  g_peers.score.bad_pkts_sent = 0;
  g_peers.score.pkts_rcvd = 0;

  g_peers.score.good_bytes_sent = 0;
  g_peers.score.bad_bytes_sent = 0;
  g_peers.score.bytes_rcvd = 0;

  g_peers.score.legit_pkts_sent = 0;
  g_peers.score.monitor_pkts_sent = 0;
  g_peers.score.unstamp_pkts_sent = 0;

  g_peers.score.legit_bytes_sent = 0;
  g_peers.score.monitor_bytes_sent = 0;
  g_peers.score.unstamp_bytes_sent = 0;

  for (i=0; i<MAX_NEIGHBORS; i++)
    {
      g_peers.peers[i].peer = 0;
      g_peers.peers[i].legit = 0;
      g_peers.peers[i].monitor = 0;
      g_peers.peers[i].victim = 0; /* Just the app to kern notifier, not used*/

      g_peers.peers[i].pppv.bw = 0;
      g_peers.peers[i].pppv.relation = UNDEFINED;
      g_peers.peers[i].pppv.leg_pkt = 0;
      g_peers.peers[i].pppv.mon_pkt = 0;
    }

  /*
  nf_register_hook(&output_chain);  
  nf_register_hook(&input_chain);  
  */
  nf_register_hook(&forward_chain);  

  /* Open /dev/stamp device
   * This device is for the app to tell kernel current stamps for neighbors */
  if (devfs_register_chrdev (STAMPDEV_MAJOR, "stamp", &stampdev_fops)) {
    printk ("stamp: unable to get major %d\n", STAMPDEV_MAJOR);
    return -EIO;
  }

  /* Open /dev/defcomc device 
   * This device is for the application to read about discovered children */
  if (devfs_register_chrdev (DEFCOMC_MAJOR, "defcomc", &defcomcdev_fops)) {
    printk ("defcomc: unable to get major %d\n", DEFCOMC_MAJOR);
    return -EIO;
  }

  return 0;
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
