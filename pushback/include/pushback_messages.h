#ifndef __PUSHBACK_MESSAGES_H
#define __PUSHBACK_MESSAGES_H

#define MAXCONGSIZE 10
#define MAXVALUESIZE 3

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

struct request_message{
  struct common_header req_header;
  char ptype_srmode;
  char max_depth;
  char depth_in_tree;
  char reserved;
  double BW_limit;
  unsigned int expiration_time;
  unsigned int status_frequency;
  struct congestion_signature sig[MAXCONGSIZE];
};

#endif
