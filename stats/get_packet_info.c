#include <sys/ioctl.h>
#include <pthread.h>
#include <string.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <netinet/in.h>
#include <linux/ip.h>
#include <linux/tcp.h>
#include <linux/udp.h>
#include <linux/icmp.h>
#include <stdio.h>
#include <math.h>
#include <asm/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <time.h>
#include <unistd.h>
#include <sys/time.h>
#include "sniff.h"

int sniff_fd;

#define PORT 7777

int GUI=0;

int main(int argc, char** argv)
{
  int sock, numbytes,i, gui_address=0, my_id=0, victim_id=0;
  struct sockaddr_in gui;
  int good = 0, bad = 0, rec = 0, tgood = 0, tbad = 0, trec = 0;
  int goodp = 0, badp = 0, recp = 0, tgoodp = 0, tbadp = 0, trecp = 0;
  long t = time(0), b = time(0);

  for(i=0;i<argc;i++)
    {
      if (!strncmp(argv[i],"-g",2))
	{
	  GUI=1;
	  gui_address = inet_addr(argv[i+1]);
	  i++;
	}
      else if (!strncmp(argv[i],"-i",2))
	{
	  my_id = atoi(argv[i+1]);
	  i++;
	}
      else if (!strncmp(argv[i],"-v",2))
	{
	  victim_id = atoi(argv[i+1]);
	  i++;
	}
    }

  /* Open sniff device */
  sniff_fd = open("/dev/sniff",O_RDONLY);
  if (sniff_fd < 0) {
     fprintf(stderr,"Could not open sniff device\n");
     exit(1);
  }

  if (GUI)
    {
      /* Initialize socket */
      sock=socket(AF_INET, SOCK_DGRAM, 0);
      
      gui.sin_family = AF_INET;   
      gui.sin_port = htons(PORT);
      gui.sin_addr.s_addr = gui_address; 
      memset(&(gui.sin_zero), '\0', 8); 

      while(1)
	{
	  struct sniff s;
	  s.good = &good;
	  s.bad = &bad;
	  s.rec = &rec;
	  s.goodp = &goodp;
	  s.badp = &badp;
	  s.recp = &recp;
	  ioctl(sniff_fd, 0, &s);
	  tgood += good;
	  tbad += bad;
	  trec += rec;
	  tgoodp += goodp;
	  tbadp += badp;
	  trecp += recp;
	  if (time(0) > t)
	    {
	      t = time(0);
	      if (t-b > 1)
		printf("%d %d %d %d %d %d %d\n",t-b,tgood, tbad, trec,
		       tgoodp, tbadp, trecp);
	      if (GUI)
		{
		  char message[200];
		  sprintf(message,"5 %d %d %d %d %d %d %d %d,",my_id,victim_id,
			  tgood,tbad,trec, tgoodp, tbadp, trecp);
		  if ((numbytes=sendto(sock, message, strlen(message), 
				       0, (struct sockaddr *)&gui, 
				       sizeof(struct sockaddr))) == -1) {
		    perror("sendto");
	      }
	    }

	      tgood = 0;
	      tbad = 0;
	      trec = 0;
	      tgoodp = 0;
	      tbadp = 0;
	      trecp = 0;
	      fflush(stdout);
	    }
	  usleep(1);
	}
    }
}









