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

//for debugging
#include <stdio.h>

#include "liblnp.h"

//#define SIG_RCV SIGRTMAX
#define SIG_RCV SIGIO
#define MAX_STAMP_PACKET 1000
#define TRANSMIT_TIMEOUT 5000
#define ACK_TIMEOUT 1000
#define LNPD_ACK_OK 0x33
#define LNPD_ACK_BAD 0x77
#define MAX_NEIGHBORS 2000
#define UDP_PORT 7777
#define DWARD_PORT 2222

typedef enum { RCV_WAIT_FIRST, RCV_WAIT_LEN, RCV_WAIT_DATA } rcv_state_t;

static int socket_fd;
static int connected;
static int tx_active;
static lnp_tx_result tx_result;
static unsigned char defcom_buffer[MAX_STAMP_PACKET];
static struct in_addr defcom_neighbors[MAX_NEIGHBORS];
static defcom_handler_t addressing_handler[256];
static rcv_state_t rcv_state;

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

void defcom_set_handler(unsigned char udp_port, defcom_handler_t handler)
{
	block_rcv();
	addressing_handler[0] = handler;
	unblock_rcv();
}

void defcom_shutdown(void)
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

/*
static void defcom_receive_packet(const unsigned char *data) {
    unsigned char length=*(data++);

    if(length>2) {
      unsigned char dest=*(data++);
      
      if(addressing_handler[port]) {
	unsigned char src=*(data++);
	addressing_handler[port](data,length-2,src);
     
      }
    }
}

static int receive_byte(unsigned char byte_read) {
	static unsigned char buffer[MAX_STAMP_PACKET];
	static int bytesRead,endOfData;

	if(rcv_state==RCV_WAIT_FIRST)
    	bytesRead=0;

	buffer[bytesRead++]=byte_read;

  	switch(rcv_state)
  	{
    case RCV_WAIT_FIRST:
    	switch ( byte_read )
    	{
    		case LNPD_ACK_OK:
    			tx_result = TX_SUCCESS;
    			tx_active = 0;
    			break;
    		case LNPD_ACK_BAD:
    			tx_result = TX_FAILURE;
    			tx_active = 0;
    			break;
    		default:
    			rcv_state++;
    	}
    	break;
	case RCV_WAIT_LEN:
		endOfData=byte_read+3;
		rcv_state++;
		break;
    case RCV_WAIT_DATA:
		if (bytesRead == endOfData)
		{
      		rcv_state = RCV_WAIT_FIRST;
			if ( transmit_ack() ) return -1;
        	if ( ! (tx_active && discard_while_tx) )
        		defcom_receive_packet(buffer);
      	}
	}
	return 0;
}
*/

int defcom_sendpkt(char* buffer, int buflen, struct in_addr to_addr)
{
  struct sockaddr_in neighbor;
  
  neighbor.sin_family = AF_INET;
  neighbor.sin_addr = to_addr;
  neighbor.sin_port = htons(UDP_PORT);
  
  sendto(socket_fd, buffer, buflen, 0,(struct sockaddr_in *) &neighbor, sizeof(neighbor));

  return 1;
}

int dward_sendpkt(char* buffer, int buflen, struct in_addr to_addr)
{
  struct sockaddr_in neighbor;
  
  neighbor.sin_family = AF_INET;
  neighbor.sin_addr = to_addr;
  neighbor.sin_port = htons(DWARD_PORT);
  
  sendto(socket_fd, buffer, buflen, 0,(struct sockaddr_in *) &neighbor, sizeof(neighbor));

  return 1;
}
  

static void rcv_handler(int signo)
{
    unsigned char buffer[MAX_STAMP_PACKET];
    struct sockaddr_in neigh_addr;
    int i, length;
    socklen_t len;

    // read to buffer
    length = recvfrom(socket_fd, buffer, sizeof(buffer), 0, 
		      (struct sockaddr_in *) &neigh_addr, &len);

    addressing_handler[0]((char *)&buffer, sizeof(buffer), 
					    (struct sockaddr_in*) &neigh_addr);

}

int defcom_init (int udp_port)
{
	struct hostent* hostentry;
	struct in_addr hostaddress;
	struct linger opt_nolinger = { 0 , 0 };
	struct sockaddr_in server_address;
        struct sigaction saction;
	
	defcom_shutdown();

	// create socket
	if ( ( socket_fd = socket(AF_INET,SOCK_DGRAM,0)) < 0 ) 
	  return -1;

	setsockopt( socket_fd, SOL_SOCKET, SO_LINGER, &opt_nolinger, 
		    sizeof(opt_nolinger) );
 	
	block_rcv();
		
	connected = 1;
	
	// setup signal handler
	saction.sa_handler = rcv_handler;
	sigemptyset(&saction.sa_mask);
	saction.sa_flags = 0;
	sigaction(SIG_RCV,&saction,NULL);

	// connect
	server_address.sin_family = AF_INET;
	server_address.sin_port = htons(UDP_PORT);
	server_address.sin_addr.s_addr = htonl(INADDR_ANY);

	if (bind(socket_fd, (struct sockaddr*)&server_address,
		    sizeof(server_address)))
	{
		return -1;
	}

    if
    (
    	fcntl(socket_fd,F_SETFL,O_ASYNC | O_NONBLOCK) ||
    	fcntl(socket_fd,F_SETOWN,getpid()) ||
	    fcntl(socket_fd,F_SETSIG,SIG_RCV)
	)
	{
		return -1;
	}
	
	unblock_rcv();
	return 1;
}
