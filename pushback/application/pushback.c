/* System includes */
/* Source file: application/main.c */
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
#include "acc.h"
#include "liblnp.h"

#define MAXCLUSTSIZE     20 //this is the same value as MAXAGGLISTSIZE

/*********** MAIN ***********/
int accdev_fd, accreaddev_fd;

AggList aggr;

/**
 * This function will open clusters.txt for reading and will then fill
 * aggr's aggregate list with aggregate elements up to MAXAGGLISTSIZE.
 * Entries to be filled are prefix, prefix_size, and count;
 **/
void set_agglist(){
	
  char buffer[300]; //will hold a line at a time from file
  FILE* ClusterList; //file descriptor
  ClusterList = fopen("clusters.txt"); //open file
  int done = 0; //used to terminate while loop for read of file

  if(ClusterList == 0){

    printk(stderr, "Could not open file\n");
    exit(1);

  }//end if
  
  //make initial read from file
  fgets(buffer, 80, ClusterList);
  printk("Prefix: %u\n", buffer);
  sscanf(buffer, "%u", aggr.agg[aggr.size].prefix);
  //convert char to unsigned int
  
  //read from file and fill aggr
  while( buffer != NULL && aggr.size < MaxClustSize ){ 
    //may need to change first constraint to !strcmp(buffer,NULL)

    fgets(buffer, 80, ClusterList);
    printk("Prefix_size: %d\n", buffer);
    sscanf(buffer, "%d", aggr.agg[aggr.size].prefix_size);
    //convert char to int
    if(buffer == NULL){

      printk("aggr not properly filled.");
      exit(1);

    }//end i
    
/*  The agg_arr values should be filled in acc.c's identify_aggregate function
 *
 *  fgets(buffer, 80, ClusterList);
 *  printk("Agg_arr: %f\n", buffer);
 *  sscanf(buffer, "%f",aggr.agg[aggr.size].agg_arr);
 *  //convert char to double
 *  if(buffer == NULL){
 *
 *    printk("aggr not properly filled.");
 *    exit(1);
 *
 *  }//end i
*/

    fgets(buffer, 80, ClusterList);
    printk("Count: %d\n", buffer);
    sscanf(buffer, "%d", aggr.agg[aggr.size].count);
    //convert char to int
    if(buffer == NULL){

      printk("aggr not properly filled.");
      exit(1);

    }//end i
    
    aggr.size++; //increase count of aggregates

    fgets(buffer, 80, ClusterList);
    printk("Prefix: %u\n", buffer);
    sscanf(buffer, "%u", aggr.agg[aggr.size].prefix);
    //convert char to unsigned int

  }//end while

}//end set_clusters

/**
 * This function will take the aggr aggregate list and pass it to the kernel
 * where it will be stored and a list of rate-limited aggregates will be set
 **/
void initKernelList(){

  return ioctl(accdev_fd, DIO_PUSHBACKADD, &aggr); //****is this right?
  
}

/* Main program */
int main(int argc, char** argv)
{
  set_agglist();
  initKernelList();
  return 0;
}
