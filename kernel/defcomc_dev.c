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

static ssize_t defcomcdev_write(struct file * file, const char * buf,
				size_t count, loff_t *ppos)
{
  return(-EIO);
}

static ssize_t defcomcdev_read(struct file * file, char * buf,
			       size_t count, loff_t *ppos)
{
  return(-EIO);
}

static int defcomcdev_open(struct inode * inode, struct file * file)
{
  return(0);
}

static int defcomcdev_release(struct inode * inode, struct file * file)
{
  return(0);
}

static int defcomcdev_ioctl(struct inode *inode, struct file *file,
			    unsigned int cmd, unsigned long arg)
{
  struct childs parms;
  /*
  if (copy_from_user(&parms, (struct childs *)arg, sizeof(struct childs)))
    return(-EFAULT);
  */
  printk("App queried kernal for table info\n");
  switch (cmd) {
  case DIO_READ:
    return get_info((struct childs *)arg);
  default:
    return -2;
  }
}

static struct file_operations defcomcdev_fops = {
	owner:		THIS_MODULE,
	write:		defcomcdev_write,
	ioctl:		defcomcdev_ioctl,
	open:		defcomcdev_open,
	release:	defcomcdev_release,
	read:		defcomcdev_read,
};



