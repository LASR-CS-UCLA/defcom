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
MODULE_PARM(victim, "s");
#endif


struct semaphore s;
char *victim = 0;

int vaddr = 0;

extern struct file_operations sniff_fops;

int good = 0;
int bad = 0;
int rec = 0;
int goodp = 0;
int badp = 0;
int recp = 0;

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

void read_buffer(int* sgood, int* sbad, int* srec,
		 int* sgoodp, int* sbadp, int* srecp)
{
  *sgood = good;
  *sbad = bad;
  *srec = rec;
  *sgoodp = goodp;
  *sbadp = badp;
  *srecp = recp;

  good = 0;
  bad = 0;
  rec = 0;
  goodp = 0;
  badp = 0;
  recp = 0;
}


/* Called whenever output packet is intercepted */
static unsigned int nf_output_packet(unsigned int hook, struct sk_buff **pskb,
				      const struct net_device *indev, 
				      const struct net_device *outdev, 
				      int (*okfn)(struct sk_buff *)) 
{ 
      struct iphdr *ip=(*pskb)->nh.iph;
      if (ip->daddr == vaddr)
	{
	  if (ip->tos == 255)
	    {
	      bad += ntohs(ip->tot_len);
	      badp++;
	    }
	  else
	    {
	      good += ntohs(ip->tot_len);
	      goodp++;
	    }
	}
      return NF_ACCEPT;
}

/* Called whenever input packet is intercepted */
static unsigned int nf_input_packet(unsigned int hook, struct sk_buff **pskb,
				      const struct net_device *indev, 
				      const struct net_device *outdev, 
				      int (*okfn)(struct sk_buff *)) 
{ 
      struct iphdr *ip=(*pskb)->nh.iph;
      if (ip->saddr == vaddr)
	{
	  rec += ntohs(ip->tot_len);
	  recp++;
	}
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
  if (victim)
    vaddr = htonl(addr(victim));
  return 0;
}


/* Restore function, called when a module is unloaded */
void cleanup_module()
{
  devfs_unregister_chrdev(SNIFF_MAJOR, "sniff");
  nf_unregister_hook(&input_chain); 
  nf_unregister_hook(&output_chain); 
}










