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

#include "stampdev.h"

static ssize_t stampdev_write(struct file * file, const char * buf,
			   size_t count, loff_t *ppos)
{
  return(-EIO);
}

static ssize_t stampdev_read(struct file * file, char * buf,
			  size_t count, loff_t *ppos)
{
  return(-EIO);
}

static int stampdev_open(struct inode * inode, struct file * file)
{
  return(0);
}

static int stampdev_release(struct inode * inode, struct file * file)
{
  return(0);
}

static int stampdev_ioctl(struct inode *inode, struct file *file,
		       unsigned int cmd, unsigned long arg)
{
  struct stampdev parms;
  
  if (copy_from_user(&parms, (struct stampdev *)arg, sizeof(struct stampdev)))
    return(-EFAULT);
  printk("Got from app legit: %d monitored: %d\n",
	 parms.legit, parms.monitor);
  switch (cmd) {
  case DIO_SETPEERMARK:
    return setpeerstamp(parms.peer, parms.legit, parms.monitor);
  case DIO_SETMYMARK:
    return setmystamp(parms.legit, parms.monitor);
  case DIO_SETVICTIM:
    return setvictim(parms.victim);
    /* Use a separate device
  case DIO_CHILD_DISCOVERED:
    return get_info();
    */
  default:
    return -2;
  }
}

static struct file_operations stampdev_fops = {
	owner:		THIS_MODULE,
	write:		stampdev_write,
	ioctl:		stampdev_ioctl,
	open:		stampdev_open,
	release:	stampdev_release,
	read:		stampdev_read,
};



