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

int main(int argc, char** argv)
{
  int sock, numbytes;
  struct sockaddr_in gui;

  sock=socket(AF_INET, SOCK_DGRAM, 0);

  gui.sin_family = AF_INET;   
  gui.sin_port = htons(PORT);
  gui.sin_addr.s_addr = inet_addr(argv[1]);
  memset(&(gui.sin_zero), '\0', 8); 
  
  if ((numbytes=sendto(sock, argv[2], strlen(argv[2]), 
		       0, (struct sockaddr *)&gui, sizeof(struct sockaddr))) == -1) {
            perror("sendto");
            exit(1);
        }
  printf("Sent %d bytes\n",numbytes);

  close(sock);
  exit(0);
}

