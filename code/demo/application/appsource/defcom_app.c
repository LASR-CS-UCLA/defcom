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

void handle_stamp(const unsigned char* buffer, int buflen, struct sockaddr_in *neigh_addr)
{
  printf("%s : %d",inet_ntoa(neigh_addr->sin_addr), *buffer);
}

int main(int argc, char** argv)
{
  char stamp = 0;
  struct in_addr to_addr;
  
  
  if (argc <= 1)
    {
      printf("Incorrect usage: ./defcom_app ip_addr");
      return -1;
    }
  
  to_addr.s_addr = inet_addr(argv[1]);

  defcom_init(0);
  defcom_set_handler(0, handle_stamp);
  
  while(1){
    defcom_sendpkt(&stamp,1,to_addr);
    stamp++;
    sleep(1);
  }
}
  
