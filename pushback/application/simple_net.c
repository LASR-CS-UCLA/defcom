#include <netdb.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <signal.h>
#include <fcntl.h>
#include <sys/time.h>
#include <sys/types.h>
#include <errno.h>
#include <stdlib.h>

//for debugging
#include <stdio.h>

#include "simple_net.h"


//#define SIG_RCV SIGRTMAX
#define SIG_RCV SIGIO
#define MAX_STAMP_PACKET 1000
#define TRANSMIT_TIMEOUT 5000
#define ACK_TIMEOUT 1000
#define LNPD_ACK_OK 0x33
#define LNPD_ACK_BAD 0x77
#define MAX_NEIGHBORS 2000
#define UDP_PORT 7777
#define GUI_PORT 4444
#define DWARD_PORT 2222

typedef enum { RCV_WAIT_FIRST, RCV_WAIT_LEN, RCV_WAIT_DATA } rcv_state_t;

static int socket_fd;
static int connected;
static int tx_active;
static rcv_state_t rcv_state;



#define MAXCONGSIZE 10
#define MAXROUTERS  10
#define MAXVALUESIZE 1

//the following commented out code is for debugging of a request message only
/*
struct common_header{
  char version_ADF;
  char msg_type;
  unsigned short ID;
  unsigned int source_IP;
  unsigned int sender_IP;
};

struct congestion_signature{
  char type;
  char length;
  unsigned short reserved_and_valuesize;
  unsigned int value[MAXVALUESIZE]; //padded to 32 bits
};

//this structure is used for request, cancel, and refresh messages.
//distinguishing between the two is done with the msg_type field of the header
struct request_message{
  struct common_header req_header;
  char ptype_srmode;
  char max_depth;
  char depth_in_tree;
  char reserved;
  double BW_limit;
  unsigned int expiration_time;
  unsigned int status_frequency;
  int cong_sig_size; //tells how many signatures there are
  struct congestion_signature sig[MAXCONGSIZE];
};
*/




void block_rcv(void)
{
	sigset_t newset;
	sigemptyset(&newset);
	sigaddset(&newset,SIG_RCV);
	sigprocmask(SIG_BLOCK,&newset,NULL);
}

void unblock_rcv(void)
{
	sigset_t newset;
	sigemptyset(&newset);
	sigaddset(&newset,SIG_RCV);
	sigprocmask(SIG_UNBLOCK,&newset,NULL);
}

void simple_net_shutdown(void)
{
    struct sigaction saction;
    	
    block_rcv();
	if (connected) close(socket_fd);
	saction.sa_handler = SIG_IGN;
    sigemptyset(&saction.sa_mask);
    saction.sa_flags = 0;
    sigaction(SIG_RCV,&saction,NULL);
	connected = 0;
	tx_active = 0;
	rcv_state = RCV_WAIT_FIRST;
	unblock_rcv();
}


//commented out code in this function was used to debug and make sure that
//the buffer sent to this function is the same as the message filled
//before this function was called
int simple_net_sendpkt(char* buffer, int buflen, struct in_addr to_addr)
{
  struct sockaddr_in neighbor;

  //struct request_message *my_requests;
  //unsigned short ID = 84;
  //my_requests = (struct request_message *) buffer;

  neighbor.sin_family = AF_INET;
  neighbor.sin_addr = to_addr;
  neighbor.sin_port = htons(UDP_PORT);

  //printf("\nsendpkt: %s\n", buffer);
  //printf("ptype_srmode: '%d' 0, max_depth: '%d' 33, depth_in_tree: '%d' 0, 
  //reserved: '%d' 0, expiration_time: %d 10000, status_freq: %d 5000, 
  //version: '%d' 0, msg_type: '%d' 36, ID: %u %u, source_IP: %u, 
  //sender_IP: %u \n", (int) my_requests->ptype_srmode, (int) my_requests->max_//depth, (int) my_requests->depth_in_tree, (int) my_requests->reserved, 
  //my_requests->expiration_time, my_requests->status_frequency, 
  //(int) my_requests->req_header.version_ADF, 
  //(int) my_requests->req_header.msg_type, 
  //my_requests->req_header.ID, (unsigned short) ID, 
  //my_requests->req_header.source_IP, 
  //my_requests->req_header.sender_IP);

  sendto(socket_fd, buffer, buflen, 0,(struct sockaddr_in *) &neighbor, 
	 sizeof(neighbor));

  return 1;
}

/**
 * Receive a message
 **/  
void simple_net_client()
{
  char buffer[MAX_STAMP_PACKET];
  struct sockaddr_in neigh_addr;
  int length;
  socklen_t len;
  fd_set readfds;

  sleep(2);

  printf("simple net client called\n");
  FD_CLR(socket_fd, &readfds);
  FD_SET(socket_fd, &readfds);
  while (1)
    {
      if (select(socket_fd+1, &readfds, NULL, NULL, NULL) == -1) 
	{
	  perror("select");
	  exit(1);
	}
      if (FD_ISSET(socket_fd,&readfds))
	{
	  // read to buffer
	  printf("reading from socket\n");
	  length = recvfrom(socket_fd, buffer, sizeof(buffer), 0, 
			    (struct sockaddr_in *) &neigh_addr, &len);
	  printf("length = %d\n", length);

	  printf("calling handle message on buffer '%s'\n", buffer);
	  handle_message((char *) &buffer, sizeof(buffer), 
			 (struct sockaddr_in*) &neigh_addr);
	}
    }
}

int simple_net_init (int udp_port)
{
     
	struct linger opt_nolinger = { 0 , 0 };
	struct sockaddr_in server_address;
	
	simple_net_shutdown();

	// create socket
	if ( ( socket_fd = socket(AF_INET,SOCK_DGRAM,0)) < 0 ){

	  printf("Socket_fd failed to initialize\n");
	  return -1;

	}//end if

	setsockopt( socket_fd, SOL_SOCKET, SO_LINGER, &opt_nolinger, 
		    sizeof(opt_nolinger) );

		
	connected = 1;
	

	// connect
	server_address.sin_family = AF_INET;
	server_address.sin_port = htons(UDP_PORT);
	server_address.sin_addr.s_addr = htonl(INADDR_ANY);

	if (bind(socket_fd, (struct sockaddr*)&server_address,
		    sizeof(server_address)))
	{

	  printf("Failed to bind socket_fd to server address %u\n", 
		 server_address.sin_addr.s_addr);
	  return -1;

	}//end if

	return 1;
}
