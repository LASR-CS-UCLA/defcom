/* System includes */
/* Source file: application/main.c */
/* Not all of these are going to be needed any more... */
#include <arpa/inet.h>
#include <time.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <signal.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/ioctl.h>
#include <netinet/in.h>
#include <netdb.h>
#include <fcntl.h>
#include <linux/types.h>

/* Our includes */
#include "constants.h"
#include "stampdev.h"
#include "kernel_comm.h"
/*#include "liblnp.h"*/

/*********** MAIN ***********/
int stamp_fd, defcomc_fd;

/**
 * Tells the kernel module to update it's table entry for the approved
 * and monitored stamps for a particular neighbor peer.
 *
 * @param neighbor_peer_IP_addr IP address of neighbor peer
 * @param approved_stamp neighbor peer's new approved stamp it's using
 * @param monitored_stamp neighbor peer's new monitored stamp it's using
 **/
int set_peer_stamp(unsigned int neighbor_peer_IP_addr, int approved_stamp, 
		   int monitored_stamp)
{ 
  struct stampdev d;
  d.peer = neighbor_peer_IP_addr;
  d.legit = approved_stamp;
  d.monitor = monitored_stamp;

  // checks to see if it read it into the struct properly
  printf("set_peer_stamp called: \tneighbor_peer_IP_addr: %i ",d.peer);
  printf("approved_stamp: %i monitored stamp: %i\n", d.legit, d.monitor);

  return ioctl(stamp_fd, DIO_SETPEERMARK, &d);
}

/**
 * Can be used to set the destination IP address of the victim (when
 * we receive an "attack alarm" control message, and also to set the
 * current rate-limit for this DefCOM router to throttle all traffic
 * whose destination matches the victim's address.
 *
 * Note at the moment, the kernel only tracks a single victim at a
 * time.  In the future the kernel will be able to track multiple
 * victims.  So for now, if you call this function a second time with
 * a different victim_IP_addr it has the effect of changing the
 * tracked victim--the old one is forgotten.  Best not to do that for
 * now.
 *
 * This function will get called multiple times (for the same victim)
 * as new bandwidth limits are assigned from parent nodes to children
 * nodes as rate-limits and topology changes throughout the
 * victim-rooted traffic tree.
 *
 * @param victim_IP_addr IP address of the victim of a DDoS attack
 * @param bandwidth_limit current maximum bytes per second allowed to
 * forward toward the victim
 **/
int set_victim_and_rl(unsigned int victim_IP_addr, int bandwidth_limit)
{
  struct stampdev d;
  d.victim = victim_IP_addr;
  d.pppv.bw = bandwidth_limit;

  printf("set_victim_and_rl called:\tvictimIP_addr: %i",d.victim);
  printf(" bandwidth_limit: %i\n", d.pppv.bw);

  /* Tell kernel module that we have a new victim / bandwidth limit */    
  return ioctl(stamp_fd, DIO_SETVICTIM, &d);
}

/**
 * The application should generate new approved and monitored stamps
 * every second. This function tells the kernel module what the new
 * stamps are so that it will start (re)stamping the headers of
 * packets destined to a known victim with one of the stamps.
 *
 * @see setpeermark() in the kernel code, handles the "other side" of
 * this.
 **/
int set_my_stamp(int my_approved_stamp, int my_monitored_stamp)
{
  struct stampdev d;
  d.legit = my_approved_stamp;
  d.monitor = my_monitored_stamp;

  printf("set_my_stamp called: \tmy_approved_stamp:");
  printf("%i my_monitored_stamp: %i\n", d.legit, d.monitor);

  return ioctl(stamp_fd, DIO_SETMYMARK, &d);
}

/**
 * This makes all the data in the kernel data structure available to
 * the application code.
 **/

/*
  struct childs get_kernel_info()
 */


void get_kernel_info(struct childs *child_ptr)
{
  printf("getinfo called: \n");

  /* This actually will populate the entire table */
  /*return child_ptr;
   */
  ioctl(defcomc_fd, DIO_READ, child_ptr);

  /* Now it's up to you to pull all of the data in the C "childs"
     structure and make it accessible to Java. */
}

/**
 * Initialization.  Opens the kernel modules virtual device drivers
 * for communication.  We should probably have a corresponding
 * shutdown function, that will close the "device files."
 **/
int init()
{
  printf("Init function called: \n");
  /* Open devices for communication with kernel */
  stamp_fd = open("/dev/stamp",O_RDONLY);
  if (stamp_fd < 0) {
    fprintf(stderr,"Could not open stamp device\n");
    exit(1);
  }

  defcomc_fd = open("/dev/defcomc",O_RDONLY);
  if (defcomc_fd < 0) {
    fprintf(stderr,"Could not open defcomc device\n");
    exit(1);
  }
  return 0;
}


/*
 * a shutdown function that closes the devices
 */
void close_devices()
{
  printf("close_devices called:\n");
  close(stamp_fd);
  close(defcomc_fd);

}
