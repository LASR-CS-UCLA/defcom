//
// API for liblnp
//

#ifndef SIMPLE_NET_H
#define SIMPLE_NET_H

// the addressing layer packet handler type
// arguments are (data,length,src_address).
typedef void (*simple_net_handler_t) (const unsigned char *, 
int, struct sockaddr_in *);

// out come of a packet transmit
typedef enum { TX_SUCCESS, TX_FAILURE, TX_ERROR } lnp_tx_result;

// initialise, connect to lnpd
// parameters:
// tcp_hostname:
//	host running lnpd to connect - ascii or dotted quad
//	0 means: default to localhost
// tcp_port:
//  portnumber to connect to
//  0 means: default to 7776
// lnp_address:
//  LNP hostaddress to use
//  0 means: default to 0x80
// lnp_mask:
//  LNP hostmask to use
//  0 means: default to 0xF0
// flags:
//	bitwise or of:
//  LNP_DISCARD_WHILE_TX :
//		discard all packets received while waiting for tx result
//
// returns:
//	INIT_OK 		ok, connected to lnp-daemon
//	INIT_BAD_PARAM 	bad parameters
//	INIT_ERROR      network error, errno is set
//	

// shutdown, disconnect
extern void simple_net_shutdown(void);

// set an addressing layer packet handler for a lnp port.
extern void simple_net_set_handler(unsigned char udp_port, 
simple_net_handler_t handler);

extern int simple_net_init(int udp_port);

extern int simple_net_sendpkt(char* , int, struct in_addr);

//
// prevent all handlers from being invoked
//
extern void block_rcv(void);

//
// unblock handlers
//
extern void unblock_rcv(void);

extern void simple_net_client();

extern void handle_message(const unsigned char*, int, 
			   struct sockaddr_in *);

#endif






