#include <linux/types.h>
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
#include <linux/errno.h>
#include <linux/fs.h>
#include <asm/uaccess.h>

#include "acc.h"

static ssize_t accdev_write(struct file * file, const char * buf,
			   size_t count, loff_t *ppos)
{
  return(-EIO);
}

static ssize_t accdev_read(struct file * file, char * buf,
			  size_t count, loff_t *ppos)
{
  return(-EIO);
}

static int accdev_open(struct inode * inode, struct file * file)
{
  return(0);
}

static int accdev_release(struct inode * inode, struct file * file)
{
  return(0);
}

static int accdev_ioctl(struct inode *inode, struct file *file,
		       unsigned int cmd, unsigned long arg)
{
  struct AggList parms;
  printk("accdev_ioctl called\n");
  if (copy_from_user(&parms, (struct AggList *)arg, 
		     sizeof(struct AggList)))
    return(-EFAULT);
  printk("Got from app aggregates\n");
  switch (cmd) {
  case DIO_PUSHBACKID: //add the cluster list to the kernel's rate limit list
    printk("ident agg kernel call\n");
    identify_aggregate(&parms);
    return 1;
    break;
  case DIO_PUSHBACKTIMER://review rate limits
    printk("Timer call to kernel\n");
    refresh(&parms);
    return 1;
  case DIO_PUSHBACKHDP://HI_DROP_PROP
    printk("HDP call to kernel\n");
    HighDropProp(&parms);
    return 1;
  case DIO_PUSHBACKAP://ALWAYS_PROP
    printk("AP call to kernel\n");
    AlwaysProp(&parms);
    break;
    // case DIO_PUSHBACKDP://DUMMY_PROP
    //DummyProp(); 
  case DIO_PUSHBACKADD://Add direct to RateLimit
    printk("AP call to kernel\n");
    addaggregate(&parms);
    break; 
  default:
    return -2;
  }
  return -3;
}

static struct file_operations accdev_fops = {
	owner:		THIS_MODULE,
	write:		accdev_write,
	ioctl:		accdev_ioctl,
	open:		accdev_open,
	release:	accdev_release,
	read:		accdev_read,
};



