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
//#include "constants.h"
#include "acc.h"
#include "simple_net.h"
#include "pushback_messages.h"

#define MaxClustSize     20 //this is the same value as MAXAGGLISTSIZE

/*********** MAIN ***********/
int accdev_fd, accreaddev_fd;

struct AggList aggr;

/**
 * This function will open clusters.txt for reading and will then fill
 * aggr's aggregate list with aggregate elements up to MAXAGGLISTSIZE.
 * Entries to be filled are prefix, prefix_size, and count;
 **/
void set_agglist(){
	
  char buffer[300];  //will hold a line at a time from file
  FILE* ClusterList; //file descriptor
  struct in_addr in;
  ClusterList = fopen("clusters.txt", "r"); //open file

  if(ClusterList == 0){

    printf("Could not open file\n");
    exit(1);

  }//end if
  
  
  
  //read from file and fill aggr
  while( (fgets(buffer, 80, ClusterList) != NULL) && (aggr.size < MaxClustSize) ){ 
    
    printf("Prefix: %s", buffer);
    inet_aton(buffer, &in);//place converted prefix into in_addr
    aggr.agg[aggr.size].prefix = in.s_addr; //copy from s_addr to prefix
    //convert char to unsigned int

    if(fgets(buffer, 80, ClusterList) == NULL){
 
      printf("If1: fgets returned NULL\n");
      exit(1);

    }//end if
    printf("Prefix_size: %s", buffer);
    sscanf(buffer, "%d", &aggr.agg[aggr.size].prefix_size);
    //convert char to int
    
    if(fgets(buffer, 80, ClusterList) == NULL){
 
      printf("If2: fgets returned NULL\n");
      exit(1);

    }//end if
    printf("Count: %s", buffer);
    sscanf(buffer, "%d", &aggr.agg[aggr.size].count);
    //convert char to int
    
    aggr.size++; //increase count of aggregates
    
  }//end while

  fclose(ClusterList);

}//end set_clusters

/**
 * This function will take the aggr aggregate list and pass it to the kernel
 * where it will be stored and a list of rate-limited aggregates will be set
 **/
int initKernelList(){

  printf("calling kernel\n");
  return ioctl(accdev_fd, DIO_PUSHBACKADD, &aggr); 
  
}

/**
 * This function will make a call to the kernel's refresh function every
 * T_REFRESH seconds.  The DIO_PUSHBACKTIMER setting will signal accdev
 * to call refresh.
 **/
void timer_call(){

  struct AggList agg;

  while(1){

    ioctl(accdev_fd, DIO_PUSHBACKTIMER, &agg);
    sleep(T_REFRESH);

  }

}

/**
 * This function is used to initialize the application threads that will
 * listen for incoming pushback messages and also call the refresh function
 * to update the RateLimit list of aggregates time in rate limiting.
 **/
void initApplication(){
  
  pthread_t threadp, threadrt;

  /* Open devices for communication with kernel */
  accdev_fd = open("/dev/accdev",O_RDONLY);
  if (accdev_fd < 0) {
    fprintf(stderr,"Could not open accdev device\n");
    exit(1);
  }

  simple_net_init(0);

  /* Start a listening and a sending thread for peer
     
   */
  pthread_create(&threadp, NULL, (void*)simple_net_client, NULL); 
  pthread_create(&threadrt, NULL, (void*)timer_call, NULL); 
}	

/**
 * This function will be called when a request message has been received
 * by the simple_net_client and the handle message function has been called.
 * It will pass information down to the kernel and add aggregates to the list
 * of rate limited aggregates.
 *
 * @param request_message *msg a pointer to a request_message struct
 **/
void receive_request_message(struct request_message *msg){
  
  unsigned short pmask = 240, srmask = 15, PType = 0, SRMode = 0;
  
 
  printf("received request function %d\n", (int) msg->max_depth);
  
  PType = (msg->ptype_srmode & pmask) >> 4;
  SRMode = (msg->ptype_srmode & srmask);
  printf("PType: %d  SRMode: %d\n", PType, SRMode);

  switch(PType){

  case 0: //HI_DROP_PROP, rate limiting, normal mode
    //figure out who to propagate to and if necessary

    break;
  case 1: //ALWAYS_PROP, rate limiting, usually knowledge of malice indicated
    //figure out who to propagate to

    break;
  case 2: //DUMMY_PROP, no rate limiting
    //figure out who to propagate to and go to MaxDepth

    break;
  default:
    printf("Invalid PType!\n");

  }//end switch

}

/**
 * Handles a pushback message UDP packet sent by a pushback router.
 * Multiplexes based on message type. This function derives from 
 * DefCom's exchange_stamps.c function handle_stamp.
 *
 * @param char* buffer a pointer to a buffer containing a pushback_message
 * @param int buflen the length of the buffer
 * @param sockaddr_in *neigh_addr not sure
 **/
void handle_message(const unsigned char* buffer, int buflen, 
		    struct sockaddr_in *neigh_addr)
{
  struct common_header *ch;
  struct request_message *msg;

  ch = (struct common_header* ) buffer;
  printf("%d\n", (int) ch->msg_type);
  switch(ch->msg_type){
  case (char) 0:
      msg = (struct request_message* ) buffer;     
      receive_request_message(msg);
    break;
  case (char) 1:

       break;
  case (char) 2:

       break;
  case (char) 3:

       break;
  }//end switch
}

/**
 * This function will send a request message that has been passed up from
 * the kernel to the neighboring peers that are responsible for passing
 * aggregate traffic downstream to this router.
 *
 * @param in_addr dest an struct with destination IP info
 * @param request_message *msg a pointer to the request message that will be
 * sent
 **/
void send_request_message(struct in_addr dest, struct request_message *msg)
{
  char buffer[300];
 
  /* Copy the victim's IP address into the datagram packet
     payload */

  strncpy(buffer, (char *) msg, sizeof(struct request_message));

  simple_net_sendpkt(buffer, sizeof(struct request_message), dest);	

}

/* Main program */
int main(int argc, char** argv)
{ 

  initApplication();
  set_agglist();
  initKernelList();

  close(accdev_fd);
  return 0;
}
