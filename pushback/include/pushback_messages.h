#ifndef __PUSHBACK_MESSAGES_H
#define __PUSHBACK_MESSAGES_H

#define MAXCONGSIZE 10
#define MAXROUTERS  10
#define MAXVALUESIZE 1

//common fields to EVERY pushback message
struct common_header{
  char version_ADF;
  char msg_type;
  unsigned short ID;
  unsigned int source_IP;
  unsigned int sender_IP;
};

//holsd the type, length, and the IP address "signatures" to rate limit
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

//used to hold my ID, some additional info, and the arrival rate of router
struct router_info{
  unsigned int ID;
  unsigned int info;//first bit is Stale bit, next 21 are reserved, last 10
                    //are depth in tree field
  double rtr_arr_rate;
};

//send some information back downstream with your current status
struct status_message{
  struct common_header req_header;
  double arr_rate;
  char SRMode_Rsrvd;
  char Height;
  unsigned short NumElem;
  struct router_info router_list[MAXROUTERS];
};
  
//to cancel aggregate rate limiting fill sig with aggregates
//that rate limiting should stop for
struct cancel_message{
  struct common_header req_header;
  struct congestion_signature sig[MAXCONGSIZE];
};

#endif
