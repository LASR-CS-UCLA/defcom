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

/*********** MAIN ***********/
int stamp_fd, defcomc_fd;
FILE* log_fs;

Aggregate Clusters[MaxClustersSize];

int ClustersSize;

void set_clusters(){
	
  char buffer[300]; //will hold a line at a time from file
  FILE* ClusterList; //file descriptor
  ClusterList = fopen("clusters.txt"); //open file

  if(ClusterList == 0){

    //printk(stderr, "Could not open file\n");
    exit(1);

  }//end if

  //read from file and fill Clusters
  while( !EOF && ClustersSize < MaxClustSize ){ 

    fgets(buffer, 80, ClusterList);
    //printk("Prefix: %u\n", buffer);
    sscanf(buffer, "%u", Clusters[ClustersSize].prefix);
    //convert char to unsigned int

    fgets(buffer, 80, ClusterList);
    //printk("Prefix_size: %d\n", buffer);
    sscanf(buffer, "%d", Clusters[ClustersSize].prefix_size);
    //convert char to int

    fgets(buffer, 80, ClusterList);
    //printk("Agg_arr: %f\n", buffer);
    sscanf(buffer, "%f", Clusters[ClustersSize].agg_arr);
    //convert char to double

    fgets(buffer, 80, ClusterList);
    //printk("Count: %d\n", buffer);
    sscanf(buffer, "%d", Clusters[ClustersSize].agg_arr);
    //convert char to int

    ClustersSize++; //increase count of aggregates

  }//end while

}//end set_clusters

/* Main program */
int main(int argc, char** argv)
{
  set_clusters();
  
  return 0;
}
