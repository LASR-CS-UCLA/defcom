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
  int gui_sock, rec_sock, numbytes, addr_len=sizeof(struct sockaddr), storelen, new_fd;
  struct sockaddr_in gui, my_addr, their_addr;
  struct timeval tv;
  fd_set readfds;
  char storebuf[STORELEN], *buf="hi";

  
  /* Socket for listening for GUI packets on local machine */
  gui_sock=socket(AF_INET, SOCK_DGRAM, 0);
  gui.sin_family = AF_INET;   
  gui.sin_port = htons(MYPORT);
  gui.sin_addr.s_addr = INADDR_ANY;
  memset(&(gui.sin_zero), '\0', 8); 

  addr_len = sizeof(struct sockaddr);

  tv.tv_sec = 0;
  tv.tv_usec = 200;


  /* Socket for receiving requests from remote machine */
  rec_sock=socket(AF_INET, SOCK_STREAM, 0);
  my_addr.sin_family = AF_INET;         // host byte order
  my_addr.sin_port = htons(PORT);     // short, network byte order
  my_addr.sin_addr.s_addr = INADDR_ANY; // automatically fill with my IP
  memset(&(my_addr.sin_zero), '\0', 8); // zero the rest of the struct

  if (bind(rec_sock, (struct sockaddr *)&my_addr, sizeof(struct sockaddr))
      == -1) {
    perror("bind");
    exit(1);
  }

  if (listen(rec_sock,10) == -1) {
    perror("listen");
    exit(1);
  }
  while(1) {  // main accept() loop
    int sin_size = sizeof(struct sockaddr_in);
    printf("Listening ...\n");
    if ((new_fd = accept(rec_sock, (struct sockaddr *)&their_addr,
			 &sin_size)) == -1) {
      perror("accept");
      continue;
    }
    printf("server: got connection from %s\n",
	   inet_ntoa(their_addr.sin_addr));
    while(1)
      {
	numbytes=recv(new_fd,storebuf, STORELEN-1,0);
	storebuf[numbytes]=0;
	printf("Received buf : %s %d\n",storebuf, numbytes);
	fflush(stdout);
	sendto(gui_sock,storebuf, numbytes, 
	       0, (struct sockaddr *)&gui, addr_len);
      }
  }

  /*
  FD_ZERO(&readfds);
  FD_SET(gui_sock, &readfds);
  storelen = 0;

  while(1)
    {
	  if ((numbytes=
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
	  }*/
  close(rec_sock);
  exit(0);
}

