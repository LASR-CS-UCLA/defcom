#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MYPORT 4444
#define PORT 1111
#define STORELEN 10000

int main(int argc, char** argv)
{
  int gui_sock, rec_sock, numbytes, addr_len=sizeof(struct sockaddr_in), storelen;
  struct sockaddr_in gui, my_addr, their_addr;
  struct timeval tv;
  fd_set readfds;
  char storebuf[STORELEN], *buf="hi";

  
  /* Socket for listening for GUI packets on local machine */
  gui_sock=socket(AF_INET, SOCK_DGRAM, 0);
  gui.sin_family = AF_INET;   
  gui.sin_port = htons(PORT);
  gui.sin_addr.s_addr = inet_addr(argv[1]);
  memset(&(gui.sin_zero), '\0', 8); 

  if (bind(gui_sock, (struct sockaddr *)&gui,
	   sizeof(struct sockaddr)) == -1) {
    perror("bind");
    exit(1);
  }
 
  addr_len = sizeof(struct sockaddr);

  tv.tv_sec = 0;
  tv.tv_usec = 200;

  FD_ZERO(&readfds);
  FD_SET(gui_sock, &readfds);
  storelen = 0;

  while(1)
    {
	  if ((numbytes=sendto(gui_sock,buf, strlen(buf), 
		       0, (struct sockaddr *)&gui, addr_len)) == -1) {
            perror("sendto");
            exit(1);
	  }
	  printf("Sent %d bytes\n",numbytes);

	  select(gui_sock+1, &readfds, NULL, NULL, &tv);
	  if (FD_ISSET(gui_sock,&readfds))
	    {
	      if ((numbytes=recvfrom(gui_sock,storebuf, STORELEN-1, 0,
				     (struct sockaddr *)&gui, &addr_len)) == -1) {
		perror("recvfrom");
		exit(1);
	      }
	      storebuf[numbytes]=0;
	      printf("Received buf : %s\n",storebuf);
	      fflush(stdout);
	    }
	  sleep(1);
    }
  close(gui_sock);
  exit(0);
}

