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
/*
MODULE_PARM(drop, "i");
MODULE_PARM(LOCAL_ADDRESS, "s");
MODULE_PARM(LOCAL_MASK, "s");
*/
#endif

/* stamps kernel module uses for this defense node, forwarding traffic */
int my_legit=255;
int my_monitor=128;

extern struct file_operations stampdev_fops;
extern struct file_operations defcomcdev_fops;


/* Filtering function, called whenever a packet is intercepted */
static unsigned int nf_packet_out(unsigned int hook, struct sk_buff **pskb,
				  const struct net_device *indev, 
				  const struct net_device *outdev, 
				  int (*okfn)(struct sk_buff *)) 
{ 
  struct iphdr *iph;

  iph = (*pskb)->nh.iph;
  iph->tos=my_legit;
  iph->check = 0;
  iph->check = ip_fast_csum((unsigned char *)iph, iph->ihl);
  return NF_ACCEPT;
}

/* Filtering function, called whenever a packet is intercepted */
static unsigned int nf_packet_in(unsigned int hook, struct sk_buff **pskb,
				 const struct net_device *indev, 
				 const struct net_device *outdev, 
				 int (*okfn)(struct sk_buff *)) 
{ 
  struct iphdr *iph;
  int child_stamp;

  iph = (*pskb)->nh.iph;
  child_stamp=iph->tos;
  if (child_stamp != 0)
    printk("Stamp detected: %d\n", child_stamp);

  return NF_ACCEPT;
}


int setpeerstamp(__u32 peer, int legit, int monitor)
{
  /* Change entry in list of peers for peer to mark */
  /* Return index from the list */
  return -1;
}

int setmystamp(int legit, int monitor)
{
  my_legit=legit;
  my_monitor=monitor;
  printk("Setting my stamps to legit: %d monitor: %d\n",
	 my_legit, my_monitor); 
  /* Change entry in list of peers for peer to mark */
  /* Return index from the list */
  return 0;
}

int get_info()
{
  return -1;
}

/*
static struct nf_hook_ops forward_chain = { { NULL, NULL }, nf_packet_passing, PF_INET, NF_IP_FORWARD, 0 }; 
*/

static struct nf_hook_ops input_chain = { { NULL, NULL }, nf_packet_in, PF_INET, NF_IP_LOCAL_IN, 0 }; 

static struct nf_hook_ops output_chain = { { NULL, NULL }, nf_packet_out, PF_INET, NF_IP_LOCAL_OUT, 0 }; 

/* Initialization function, called when a module is loaded */
int init_module()
{
  nf_register_hook(&output_chain);  
  nf_register_hook(&input_chain);  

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
  nf_unregister_hook(&output_chain); 
  nf_unregister_hook(&input_chain); 
}
