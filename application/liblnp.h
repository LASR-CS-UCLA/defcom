//
// API for liblnp
//

#ifndef LIBLNP_H
#define LIBLNP_H

#define STMPPKT  (char) 0
#define ATCKPKT  (char) 1
#define RLPKT    (char) 2
/* New Snort rules received from inline_snort (locally) */
#define SNORTPKT (char) 3 
/* New Snort rules received from a DefCOM peer neighbor */
#define RULEPKT  (char) 4

// the addressing layer packet handler type
// arguments are (data,length,src_address).
typedef void (*defcom_handler_t) (const unsigned char *, 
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

// shutdown lnp, disconnect
extern void defcome_shutdown(void);

// set an addressing layer packet handler for a lnp port.
extern void defcom_set_handler(unsigned char udp_port, 
defcom_handler_t handler);

extern int defcom_init(int udp_port);

extern int defcom_sendpkt(char* , int, struct in_addr, int);
extern int dward_sendpkt(char* , int, struct in_addr);

//
// prevent all handlers from being invoked
//
extern void block_rcv(void);

//
// unblock handlers
//
extern void unblock_rcv(void);

#endif






