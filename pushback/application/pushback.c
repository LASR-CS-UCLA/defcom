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
//#define AS_BOUNDARY      1  //used if this router is a boundary AS router

/*********** MAIN ***********/
int accdev_fd, accreaddev_fd;
unsigned long ID = 0;

struct Neighbors my_neighbors; //my neighbors list
struct AggList aggr;       //this structure will be passed to the kernel filled
pthread_mutex_t mutey;     //a mutex lock used to eliminate race cond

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
void initKernelList(){

  printf("calling kernel\n");
  /* Open devices for communication with kernel */
  accdev_fd = open("/dev/accdev",O_RDONLY);
  if(accdev_fd < 0) {
    fprintf(stderr,"Could not open accdev device\n");
    exit(1);
  }
  pthread_mutex_lock(&mutey);
  ioctl(accdev_fd, DIO_PUSHBACKID, &aggr);
  pthread_mutex_unlock(&mutey);
  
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

  printf("in send req message function\n");

  printf("ptype_srmode: %d 0, max_depth: %d 33, depth_in_tree: %d 0, 
reserved: %d 0, expiration_time: %d 10000, status_freq: %d 5000, 
version: %d 0, msg_type: %d 36, ID: %u %u, source_IP: %u %s, 
sender_IP: %u %s\n", (int) msg->ptype_srmode, (int) msg->max_depth, 
	 (int) msg->depth_in_tree, (int) msg->reserved, 
	 msg->expiration_time, msg->status_frequency, 
	 (int) msg->req_header.version_ADF,
	 (int) msg->req_header.msg_type, msg->req_header.ID, 
	 (unsigned short) ID, msg->req_header.source_IP, 
	 inet_ntoa(my_neighbors.MY_IP), 
	 msg->req_header.sender_IP, 
	 inet_ntoa(my_neighbors.MY_IP));
  
  printf("char msg: %s\n", (char *) msg);
  strncpy(buffer, (char *) msg, sizeof(struct request_message));
  printf("size of req message being sent: %d\n",
	 sizeof(struct request_message));
  
  printf("sending packet to %s:\n%s\n\n", inet_ntoa(dest), buffer);
  simple_net_sendpkt(buffer, sizeof(struct request_message), dest);	

}


/**
 * This function will make a call to the kernel's refresh function every
 * T_REFRESH seconds.  The DIO_PUSHBACKTIMER setting will signal accdev
 * to call refresh.
 **/
void timer_call(){

  struct AggList agg;
  struct request_message my_requests;
  struct in_addr out;
  int i;

  sleep(3);//allow for setup time in kernel

  while(1){

    printf("timer call called\n");
    pthread_mutex_lock(&mutey);
    ioctl(accdev_fd, DIO_PUSHBACKTIMER, &agg);
    pthread_mutex_unlock(&mutey);
    
    printf("Made kernel call to get pshreq aggregates\n");

    my_requests.cong_sig_size = agg.size; //set the number of signatures
    //add signatures we want to send to our neighbors to a pushback req msg
    for(i = 0; i < agg.size; i++){

      my_requests.sig[i].value[0] = agg.agg[i].prefix;
      my_requests.sig[i].type = (char) 1;
      my_requests.sig[i].length = (char) 32;
      my_requests.sig[i].reserved_and_valuesize = 
	(unsigned short) agg.agg[i].prefix_size;

      printf("%d value: %u %u\t, type: %s 1\t, length: %s 32\t, 
resandvalsize: %u %u\n", i, my_requests.sig[i].value[0], agg.agg[i].prefix, 
	     &my_requests.sig[i].type, &my_requests.sig[i].length,
	     my_requests.sig[i].reserved_and_valuesize, 
	     (unsigned short) agg.agg[i].prefix_size);
	
    }//end for
      
    //add remaining field data, these can all be adjusted
    //if(ALARM == 1) set ptype to 1 if malicious, this can be added later
    my_requests.ptype_srmode = (char) 0;
    my_requests.max_depth = (char) 33;
    my_requests.depth_in_tree = (char) 0;
    my_requests.reserved = (char) 0;
    my_requests.expiration_time = 10000;//this should be 10 seconds
    my_requests.status_frequency = 5000;//this should be 5 seconds
    my_requests.req_header.version_ADF = (char) 0;
    my_requests.req_header.msg_type = (char) 36;
    my_requests.req_header.ID = (unsigned short) ID++;
    my_requests.req_header.source_IP = my_neighbors.MY_IP.s_addr;
    my_requests.req_header.sender_IP = my_neighbors.MY_IP.s_addr;

    /*
printf("ptype_srmode: '%d' 0, max_depth: '%d' 33, depth_in_tree: '%d' 0, 
reserved: '%d' 0, expiration_time: %d 10000, status_freq: %d 5000, 
version: '%d' 0, msg_type: '%d' 36, ID: %u %u, source_IP: %u '%s', 
sender_IP: %u '%s'\n", (int) my_requests.ptype_srmode, (int) my_requests.max_depth, (int) my_requests.depth_in_tree, (int) my_requests.reserved, 
	   my_requests.expiration_time, my_requests.status_frequency, 
	   (int) my_requests.req_header.version_ADF, 
	   (int) my_requests.req_header.msg_type, 
	   my_requests.req_header.ID, (unsigned short) ID, 
	   my_requests.req_header.source_IP, inet_ntoa(my_neighbors.MY_IP), 
	   my_requests.req_header.sender_IP, 
	   inet_ntoa(my_neighbors.MY_IP));
    */

    // Send requests to neighbors.
    
    printf("sending kernel's request list to:\n");
    for(i = 0; i < my_neighbors.size; i++){//send to the neighbors
      
      out.s_addr = my_neighbors.neighbors[i].s_addr;
      //store destination IP in s_addr
      printf("%s with max depth: %d and my depth: %d\n", 
	     inet_ntoa(out), (int) my_requests.max_depth, 
	     (int) my_requests.depth_in_tree); 
      send_request_message(out, &my_requests);
      
    }//end for
       
    sleep(T_REFRESH);
 
  }//end while

}//end timer call function

/**
 * This function is used to initialize the application threads that will
 * listen for incoming pushback messages and also call the refresh function
 * to update the RateLimit list of aggregates time in rate limiting.
 **/
void initApplication(){
  
  pthread_t threadp, threadrt;
  char buffer[300];  //will hold a line at a time from file
  FILE* neigh; //file descriptor
  struct in_addr in;
  neigh = fopen("neighbors.txt", "r"); //open file

  if(neigh == 0){

    printf("Could not open file neighbors.txt\n");
    exit(1);

  }//end if
  
  if(fgets(buffer, 80, neigh) == NULL){

    printf("ERROR READING MY_IP\n");
    exit(1);

  }//end if

  inet_aton(buffer, &in); //set MY_IP to be the first line of neighbors.txt
  my_neighbors.MY_IP.s_addr = in.s_addr;
  printf("My IP: %s\n", buffer);

  //read from file and fill neighbors list
  while((fgets(buffer, 80, neigh) != NULL) && 
	(my_neighbors.size < MAXNEIGHBORS)){ 
    
    inet_aton(buffer, &in);//place converted IP into in_addr
    my_neighbors.neighbors[my_neighbors.size].s_addr = in.s_addr; 
    printf("neighbors IP: %s\n", buffer);
    //copy from s_addr to neighbors array
    
    my_neighbors.size++; //increase count of aggregates
    
  }//end while

  fclose(neigh);

  pthread_mutex_init(&mutey, NULL);
  if(simple_net_init(0) == -1) printf("Simple_net_init failed\n");

  /* Start a listening and a sending thread for peer */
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
  int i, j, match = 0, maxd = (int) msg->max_depth;
  unsigned int psize;
  struct in_addr out;
  struct AggList RLcopy, temp;
  struct AggList newAggs; //to be passed to kernel to add to rate lim agg list
  struct request_message my_requests;
 
  printf("receive request function '%d'\n", (int) msg->max_depth);
  
  /* Some initializations */
  my_requests.cong_sig_size = 0;
  my_requests.BW_limit = 0;
  newAggs.size = 0;
  PType = (msg->ptype_srmode & pmask) >> 4;//get most sig 4 bits of ptype field
  SRMode = (msg->ptype_srmode & srmask);   //get least sig 4 bits of srmode 
  printf("ptype_srmode: %d  PType: %d  SRMode: %d  maxd: %d  depth: %d\n",
	 msg->ptype_srmode, PType, SRMode, maxd, (int) msg->depth_in_tree);

  //conditions of propagation
  if((maxd == 255) || 
     //  || ((int) msg->max_depth == 254 && AS_BOUNDARY == 0) //boundary cond
     ((((int) (msg->depth_in_tree)) + 1) < (int) msg->max_depth)){

    /*
     * In all of the following cases, it is assumed a destination IP prefix
     * is stored in the value[0] spot of congestion signature field of msg.
     * Thus, all messages are type 1.
     *
     * To be added: depth of propagation handling, expiration time handling
     */
    switch(PType){
      
    case 0: //HI_DROP_PROP, rate limiting, normal mode
      //figure out who to propagate to and if necessary
      
      printf("HI_DROP_PROP req message received\n");

      pthread_mutex_lock(&mutey);
      ioctl(accdev_fd, DIO_PUSHBACKHDP, &RLcopy);
      
      temp.size = 0;
      for(i = 0; i < msg->cong_sig_size; i++){
	
	psize = 255 & msg->sig[i].reserved_and_valuesize; 
	//determine the prefix length

	match = 0;
	
	for(j = 0; j < RLcopy.size; j++){
	  
	 //check if sig prefix matches RateLimit prefix masked to size of sig's
	  if(msg->sig[i].value[0] == (RLcopy.agg[j].prefix &((2^psize) - 1))){
	    
	    //add this prefix to the propagate list
	    my_requests.sig[my_requests.cong_sig_size].value[0] = 
	      msg->sig[i].value[0];
	    my_requests.sig[my_requests.cong_sig_size].type = 
	      msg->sig[i].type;
	    my_requests.sig[my_requests.cong_sig_size].length = 
	      msg->sig[i].length;
	    my_requests.sig[my_requests.cong_sig_size].reserved_and_valuesize =
	      msg->sig[i].reserved_and_valuesize;	    
	   
	   //find minimum of two limits for aggregate and add to BW_limit field
	    if(msg->BW_limit/msg->cong_sig_size < RLcopy.agg[j].limit){

	      my_requests.BW_limit = my_requests.BW_limit + 
		msg->BW_limit/msg->cong_sig_size;
	      RLcopy.agg[j].limit = msg->BW_limit/msg->cong_sig_size;
	      //adjust RL's limit

	    }//end if
	    else my_requests.BW_limit = my_requests.BW_limit +
		   RLcopy.agg[j].limit;
	    
	    my_requests.cong_sig_size++; //increase size count
	    
	    match = 1;
	  }//end if
	  
	}//end for
	
	//if no match is found, then add aggregate to RateLimit list
	if((match == 0) && (RLcopy.size + temp.size < MAXAGGLISTSIZE)){
	  
	  temp.agg[temp.size].prefix = msg->sig[i].value[0];
	  temp.agg[temp.size].prefix_size = psize;
	  temp.agg[temp.size].limit = msg->BW_limit/msg->cong_sig_size;
	  temp.agg[temp.size].count = 0;
	  temp.agg[temp.size].agg_arr = 0;
	  temp.agg[temp.size].time_in_list = 0;
	  temp.size++;

	}//end if

      }//end for

      ioctl(accdev_fd, DIO_PUSHBACKADD, &temp);//add temp to RateLimit list
      pthread_mutex_unlock(&mutey);
    
      //add remaining field data
      my_requests.ptype_srmode = msg->ptype_srmode;
      my_requests.max_depth = msg->max_depth;
      my_requests.depth_in_tree = msg->depth_in_tree + 1;
      my_requests.reserved = msg->reserved;
      my_requests.expiration_time = msg->expiration_time + 500;
      my_requests.status_frequency = msg->status_frequency;
      my_requests.req_header.version_ADF = msg->req_header.version_ADF;
      my_requests.req_header.msg_type = msg->req_header.msg_type;
      my_requests.req_header.ID = msg->req_header.ID;
      my_requests.req_header.source_IP = msg->req_header.source_IP;
      my_requests.req_header.sender_IP = my_neighbors.MY_IP.s_addr;
        
      /*
       * At this point, neighbors are sent messages to propagate and honor as 
       * they will. For temporary simplicity, all neighbors are sent messages.
       * In practice, only neighbors that forward aggregate traffic downstream
       * to this router should receive request messages. This should be based
       * off of a more complex system of determining which neighbors forward
       * which IP traffic to this router by viewing the drop log of this router
       * and associating the dropped packets with their source router.
       */
      printf("propagating hi drop prop list to:\n");
      for(i = 0; i < my_neighbors.size; i++){//send to the neighbors

	out.s_addr = my_neighbors.neighbors[i].s_addr;
	//store destination IP in s_addr
	printf("%u with max depth: %d and my depth: %d\n",
	       out.s_addr, my_requests.max_depth, my_requests.depth_in_tree);
	send_request_message(out, &my_requests);

      }//end for
      
      break;
    case 1: //ALWAYS_PROP, rate limiting, usually knowledge of malice indicated
      //figure out who to propagate to
     
      printf("ALWAYS_PROP req message received\n");

      msg->depth_in_tree++; //set a couple fields
      msg->req_header.sender_IP = my_neighbors.MY_IP.s_addr;

      //copy the signatures into an AggList to pass to kernel
      for(newAggs.size = 0; newAggs.size < msg->cong_sig_size; newAggs.size++){
	
	newAggs.agg[newAggs.size].prefix = msg->sig[newAggs.size].value[0];
	newAggs.agg[newAggs.size].limit = msg->BW_limit/msg->cong_sig_size;
	psize = 255 & msg->sig[i].reserved_and_valuesize;
	newAggs.agg[newAggs.size].prefix_size = psize;
	newAggs.agg[newAggs.size].count = 0;
	newAggs.agg[newAggs.size].agg_arr = 0;
	newAggs.agg[newAggs.size].time_in_list = 0;
	    
      }//end for

      pthread_mutex_lock(&mutey);
      ioctl(accdev_fd, DIO_PUSHBACKAP, &newAggs);
      //add new aggs direct to kernel
      pthread_mutex_unlock(&mutey);

      printf("propagating always prop list to:\n");
      //send message propagated directly to neighbors
      for(i = 0; i < my_neighbors.size; i++){//send to the neighbors

	out.s_addr = my_neighbors.neighbors[i].s_addr;
	//store destination IP in s_addr
	printf("%u with max depth: %d and my depth: %d\n",
	       out.s_addr, my_requests.max_depth, my_requests.depth_in_tree);
	send_request_message(out, msg);

      }//end for
            
      break;
    case 2: //DUMMY_PROP, no rate limiting
      //figure out who to propagate to and go to MaxDepth
      
      printf("DUMMY_PROP req message received\n");

      msg->depth_in_tree++; //set a couple fields
      msg->req_header.sender_IP = my_neighbors.MY_IP.s_addr;

      /* Add status returning info that is sent to the source of the request */

      printf("propagating dummy prop list to:\n");
      //send message propagated directly to neighbors
      for(i = 0; i < my_neighbors.size; i++){//send to the neighbors

	out.s_addr = my_neighbors.neighbors[i].s_addr;
	//store destination IP in s_addr
	printf("%u with max depth: %d and my depth: %d\n",
	       out.s_addr, my_requests.max_depth, my_requests.depth_in_tree);
	send_request_message(out, msg);

      }//end for

      break;
    default:
      printf("Invalid PType!\n");
      
    }//end switch
    
  }//end if

  else printf("max depth reached. Propagation terminated.\n");    

}//end receive_message function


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
  printf("msg type: %d\n", (int) ch->msg_type);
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


/* Main program */
int main(int argc, char** argv)
{ 

  set_agglist();
  initKernelList();
  initApplication();  
  
  printf("sleeping\n");
  sleep(17);
  printf("about to close\n");
  close(accdev_fd);
  return 0;
}
