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
  ioctl(accdev_fd, DIO_PUSHBACKID, &aggr); //kernel call do identify_aggr func
  pthread_mutex_unlock(&mutey);
  
}

/**
 * TO BE IMPLEMENTED
 *
 * @param in_addr dest an struct with destination IP info
 * @param cancel_message *msg a pointer to the cancel message that will be
 * sent
 **/
void send_cancel_message(struct in_addr dest, struct cancel_message *msg)
{
  char buffer[300];
 
  printf("in send can message function\n");

}//end send cancel message function

/**
 * TO BE IMPLEMENTED
 *
 * @param in_addr dest an struct with destination IP info
 * @param request_message *msg a pointer to the refresh message that will be
 * sent
 **/
void send_refresh_message(struct in_addr dest, struct request_message *msg)
{
  char buffer[300];
 
  printf("in send ref message function\n");

}//end send refresh message function

/**
 * TO BE IMPLEMENTED
 *
 * @param in_addr dest an struct with destination IP info
 * @param status_message *msg a pointer to the status message that will be
 * sent
 **/
void send_status_message(struct in_addr dest, struct status_message *msg)
{
  char buffer[300];
 
  printf("in send stat message function\n");

}//end send status message function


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
 
  printf("in send req message function\n");

  printf("the following values should match for each field\n
ptype_srmode: %d 0, max_depth: %d 33, depth_in_tree: %d 0,\n 
reserved: %d 0, expiration_time: %d 10000, status_freq: %d 5000,\n 
version: %d 0, msg_type: %d 0, ID: %u %u, source_IP: %u %s,\n 
sender_IP: %u %s\n", (int) msg->ptype_srmode, (int) msg->max_depth, 
	 (int) msg->depth_in_tree, (int) msg->reserved, 
	 msg->expiration_time, msg->status_frequency, 
	 (int) msg->req_header.version_ADF,
	 (int) msg->req_header.msg_type, msg->req_header.ID, 
	 (unsigned short) ID, msg->req_header.source_IP, 
	 inet_ntoa(my_neighbors.MY_IP), 
	 msg->req_header.sender_IP, 
	 inet_ntoa(my_neighbors.MY_IP));
  
  //copy the msg to a char * buffer such that it can be added to a packet and
  //sent to another router by the sendpkt function (which uses a char *)
  memcpy(buffer, (const char *) msg, sizeof(struct request_message));
  printf("size of req message being sent: %d\n",
	 sizeof(struct request_message));
  
  printf("sending packet to %s:\n\n", inet_ntoa(dest));
  simple_net_sendpkt(buffer, sizeof(struct request_message), dest);	

}


/**
 * This function will make a call to the kernel's refresh function every
 * T_REFRESH seconds.  The DIO_PUSHBACKTIMER setting will signal accdev
 * to call refresh. Aggregates returned by the kernel will be added to a
 * request message for this router to send upstream to its neighbors. 
 * Eventually, with full implementation, it will be desirable to have a
 * look up to the drop log to determine which upstream routers are forwarding
 * aggregate traffic to this router and those are the routers that request 
 * messages are sent to.
 **/
void timer_call(){

  struct AggList agg; //local storage of aggregate list
  struct request_message my_requests; //will hold data attained from kernel
  struct in_addr out; //where to send to
  int i;

  sleep(3);//allow for setup time in kernel

  while(1){

    printf("timer call function called\n");
    pthread_mutex_lock(&mutey);
    ioctl(accdev_fd, DIO_PUSHBACKTIMER, &agg);//call kernel and go to refresh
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

      printf("%d value: %u %u, type: %s 1, length: %s 32, 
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
    my_requests.req_header.msg_type = (char) 0;
    my_requests.req_header.ID = (unsigned short) ID++;
    my_requests.req_header.source_IP = my_neighbors.MY_IP.s_addr;
    my_requests.req_header.sender_IP = my_neighbors.MY_IP.s_addr;

   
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
       
    sleep(T_REFRESH);//sleep for a while and then make new list to send
 
  }//end while

}//end timer call function

/**
 * This function is used to initialize the application threads that will
 * listen for incoming pushback messages and also call the refresh function
 * to update the RateLimit list of aggregates time in rate limiting. Reading 
 * from neighbors.txt attains the IP address of this router and stores it in
 * the MY_IP field of the my_neighbors structure. Lines following the first
 * in the txt file will have IP addresses of neighbors that will be added
 * to the my_neighbors struct as well.
 **/
void initApplication(){
  
  pthread_t threadp, threadrt; //new threads to listen and refresh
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
  printf("My IP: %s\n", buffer); //print in dot notation

  //read from file and fill neighbors list with neighbor IPs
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
 * TO BE IMPLEMENTED
 * Will handle refresh messages that update aggregate fields of aggregates
 * already being rate limited based on ID and IP signature.
 *
 * @param reqyest_message *msg a pointer to a request message
 **/
void receive_refresh_message(struct request_message *msg){

}//end receive refresh message function

/**
 * TO BE IMPLEMENTED
 * Will handle status messages that allow this router to know what is going on
 * in terms of rate limiting upstream that was set by request of this router.
 *
 * @param status_message *msg a status message pointer 
 **/
void receive_status_message(struct status_message *msg){

}//end receive status message function

/**
 * TO BE IMPLEMENTED
 * Will handle cancel messages that cancel rate limiting in the kernel if the
 * IPs in the kernel match the signature in the cancel message.
 * 
 * @param cancel_message *msg pointer to a received cancel message
 **/
void receive_cancel_message(struct cancel_message *msg){

}//end receive status message function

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
  struct AggList RLcopy, temp; //RLcopy = RateLimit list, temp gets added to 
                               //kernel RateLimit list with new aggregate
  struct AggList newAggs; //to be passed to kernel to add to rate lim agg list
  struct request_message my_requests;
 
  printf("receive request message function\n");
  
  /* Some initializations */
  my_requests.cong_sig_size = 0;//set signature count to 0
  my_requests.BW_limit = 0;     //same with bandwith limit
  newAggs.size = 0;             //and size of newAggs
  PType = (msg->ptype_srmode & pmask) >> 4;//get most sig 4 bits of ptype field
  SRMode = (msg->ptype_srmode & srmask);   //get least sig 4 bits of srmode 

  printf("ptype_srmode: %d  PType: %d  SRMode: %d  maxd: %d  depth: %d\n\n",
	 msg->ptype_srmode, PType, SRMode, maxd, (int) msg->depth_in_tree);

  //conditions of propagation are that if max depth is 255 propagate
  //indefinitely. if the current depth + 1 < max_depth then propagate as well.
  //otherwise, dont propagate further upstream.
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
      //figure out who to propagate to and if necessary. Condition for 
      //necessary propagation is that if the message received has aggregates
      //that are also already in the kernel list of aggregates, then propagate.
      //otherwise just add the new aggregates to the kernel list.
      
      printf("HI_DROP_PROP req message received\n");

      pthread_mutex_lock(&mutey);
      ioctl(accdev_fd, DIO_PUSHBACKHDP, &RLcopy); //call kernel HDP function
      
      temp.size = 0;
      for(i = 0; i < msg->cong_sig_size; i++){
	
	psize = 255 & msg->sig[i].reserved_and_valuesize; 
	//determine the prefix length

	match = 0;
	
	for(j = 0; j < RLcopy.size; j++){
	  
	 //check if sig prefix matches RateLimit prefix masked to size of sig's
	  if(msg->sig[i].value[0] == (RLcopy.agg[j].prefix &((2^psize) - 1))){
	    
	    //if so we have a match. add this prefix to the propagate list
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
	    
	    match = 1;//we found a match 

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
       * and associating the dropped packets with their source router. Also, 
       * receiving routers should not necessarily always add the new aggregates
       * to their list. But for simplicity, that occurs here.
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
      //here we always propagate whatever list we received to the proper
      //routers upstream
     
     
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
      ioctl(accdev_fd, DIO_PUSHBACKAP, &newAggs); //kernel call to AP function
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
      //right now every neighbor would get this propagation, but in full
      //implementation, this too should only propagate to upstream routers
      //that forward aggregate traffic downstream to this router.
      
      printf("DUMMY_PROP req message received\n");

      msg->depth_in_tree++; //set a couple fields
      msg->req_header.sender_IP = my_neighbors.MY_IP.s_addr;


      /* 
       * Here some additional status info should be set up in a status message
       * struct and this is then returned to the source of the original 
       * request.
       */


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

  struct common_header *ch;    //will read the message type from the packet
  struct request_message *msg; //for request messages
  //struct status_message *smsg; //for status messages
  //struct cancel_message *cmsg; //for cancel messages

  ch = (struct common_header* ) buffer;
  printf("msg type: %d\n", (int) ch->msg_type);
  switch(ch->msg_type){

  case (char) 0: //for request messages

      msg = (struct request_message* ) buffer;     
      receive_request_message(msg);
      break;

  case (char) 1: //for refresh messages, same as request message
                 //but only used to refresh upstream router limits and such
                 //in case of crash. If ID is the same as a message in kernel
                 //list then just update kernel values to these. 
    //NOT DONE
    
    //msg = (struct request_message* ) buffer;     
    //receive_refresh_message(msg);
    break;

  case (char) 2: //for status messages

    //NOT DONE

    //smsg = (struct status_message* ) buffer;     
    //receive_status_message(smsg);
    break;

  case (char) 3: //for cancel messages
                 //same as a common header field

    //cmsg = (struct cancel_message* ) buffer;     
    //receive_cancel_message(cmsg);
    break;

  default: printf("invalid message received!\n");
    
  }//end switch
 
}//end handle message function


/* Main program */
int main(int argc, char** argv)
{ 

  set_agglist();
  initKernelList();
  initApplication();  
  
  printf("sleeping\n");

  sleep(T_REFRESH + 2); //sleep long enough for refresh to go through 3 cycles
  //and then send request messages that are loaded from clusters.txt

  printf("about to close\n");
  close(accdev_fd);
  return 0;
}
