#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 4444
#define MYPORT 1111
#define MAXBUFLEN 100
#define STORELEN 10000

int main(int argc, char** argv)
{
  int gui_sock, rec_sock, numbytes, addr_len, storelen;
  struct sockaddr_in gui, my_addr, their_addr;
  struct timeval tv;
  fd_set readfds;
  char buf[MAXBUFLEN], storebuf[STORELEN];
  int tcp_sock;

  
  /* Socket for listening for GUI packets on local machine */
  gui_sock=socket(AF_INET, SOCK_DGRAM, 0);
  gui.sin_family = AF_INET;   
  gui.sin_port = htons(PORT);
  gui.sin_addr.s_addr = INADDR_ANY;
  memset(&(gui.sin_zero), '\0', 8); 
 
  if (bind(gui_sock, (struct sockaddr *)&gui,
	   sizeof(struct sockaddr)) == -1) {
    perror("bind");
    exit(1);
  }

  /* Socket for receiving requests from remote machine */
  rec_sock=socket(AF_INET, SOCK_STREAM, 0);
  my_addr.sin_family = AF_INET;         // host byte order
  my_addr.sin_port = htons(MYPORT);     // short, network byte order
  my_addr.sin_addr.s_addr = INADDR_ANY; // automatically fill with my IP
  memset(&(my_addr.sin_zero), '\0', 8); // zero the rest of the struct

  if (connect(rec_sock, (struct sockaddr *)&my_addr,
	      sizeof(struct sockaddr)) == -1) {
    perror("connect");
    exit(1);
  }
  else printf("Connected!");
  send(rec_sock,"hi",2,0);

  /*  if ((numbytes=recv(sockfd, buf, MAXDATASIZE-1, 0)) == -1) {
    perror("recv");
    exit(1);
  }
  if (bind(rec_sock, (struct sockaddr *)&my_addr,
	   sizeof(struct sockaddr)) == -1) {
    perror("bind");
    exit(1);
  }
  addr_len = sizeof(struct sockaddr);

  tv.tv_sec = 0;

  FD_ZERO(&readfds);
  FD_SET(gui_sock, &readfds);
  FD_SET(rec_sock, &readfds);
  storelen = 0;

  while(1)
    {
      // don't care about writefds and exceptfds:
      select(rec_sock+1, &readfds, NULL, NULL, &tv);


      if (FD_ISSET(rec_sock,&readfds))
	{
	  if ((numbytes=recvfrom(rec_sock,buf, MAXBUFLEN-1, 0,
			 (struct sockaddr *)&their_addr, &addr_len)) == -1) {
	    perror("recvfrom");
	    exit(1);
	  }
	  buf[numbytes]=0;
	  printf("Received request %s\n",buf);
	  
	  if ((numbytes=sendto(rec_sock, storebuf, storelen, 
		       0, (struct sockaddr *)&their_addr, addr_len)) == -1) {
            perror("sendto");
            exit(1);
	  }
	  printf("Sent %d bytes\n",numbytes);
	  storelen = 0;
	  FD_ZERO(&readfds);
	  FD_SET(gui_sock, &readfds);
	  FD_SET(rec_sock, &readfds);
	}

      if (FD_ISSET(gui_sock,&readfds))
	{
	  if ((numbytes=recvfrom(gui_sock,buf, MAXBUFLEN-1, 0,
			 (struct sockaddr *)&their_addr, &addr_len)) == -1) {
	    perror("recvfrom");
	    exit(1);
	  }
	  buf[numbytes]=0;
	  strcat(storebuf+storelen,buf);
	  storelen+=numbytes;
	  printf("Buf now : %s storelen %d\n",storebuf, storelen);
	  fflush(stdout);
	  FD_ZERO(&readfds);
	  FD_SET(gui_sock, &readfds);
	  FD_SET(rec_sock, &readfds);
	}
	}*/

  close(gui_sock);
  close(rec_sock);
  exit(0);
}

