/* System includes */
#include <linux/time.h> 
#include <linux/config.h>  
#include <linux/slab.h> 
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

#include "sniff.h"

/* Command line initialization parameter */
#if LINUX_VERSION_CODE >= KERNEL_VERSION(2,2,0)
#endif

struct semaphore s;

extern struct file_operations sniff_fops;

int good = 0;
int bad = 0;
int rec = 0;

void read_buffer(int* sgood, int* sbad, int* srec)
{
  *sgood = good;
  *sbad = bad;
  *srec = rec;
  good = 0;
  bad = 0;
  rec = 0;
}


/* Called whenever output packet is intercepted */
static unsigned int nf_output_packet(unsigned int hook, struct sk_buff **pskb,
				      const struct net_device *indev, 
				      const struct net_device *outdev, 
				      int (*okfn)(struct sk_buff *)) 
{ 
      struct iphdr *ip=(*pskb)->nh.iph;
      if (ip->tos == 255)
	bad += ntohs(ip->tot_len);
      else
	good += ntohs(ip->tot_len);
      return NF_ACCEPT;
}

/* Called whenever input packet is intercepted */
static unsigned int nf_input_packet(unsigned int hook, struct sk_buff **pskb,
				      const struct net_device *indev, 
				      const struct net_device *outdev, 
				      int (*okfn)(struct sk_buff *)) 
{ 
      struct iphdr *ip=(*pskb)->nh.iph;
      rec += ntohs(ip->tot_len);
      return NF_ACCEPT;
}

static struct nf_hook_ops input_chain = { { NULL, NULL }, nf_input_packet, PF_INET, NF_IP_LOCAL_IN, 0 }; 
static struct nf_hook_ops output_chain = { { NULL, NULL }, nf_output_packet, PF_INET, NF_IP_LOCAL_OUT, 0 }; 

/* Initialization function, called when a module is loaded */
int init_module()
{
  /* Open SNIFF device */
  if (devfs_register_chrdev (SNIFF_MAJOR, "sniff", &sniff_fops)) {
    printk ("sniff: unable to get major %d\n", SNIFF_MAJOR);
    return -EIO;
  }
  nf_register_hook(&input_chain);
  nf_register_hook(&output_chain);
  return 0;
}


/* Restore function, called when a module is unloaded */
void cleanup_module()
{
  devfs_unregister_chrdev(SNIFF_MAJOR, "sniff");
  nf_unregister_hook(&input_chain); 
  nf_unregister_hook(&output_chain); 
}










