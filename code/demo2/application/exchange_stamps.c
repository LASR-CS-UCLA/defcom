/* System includes */
/* Source file: application/main.c */
#include <arpa/inet.h>
#include <time.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <signal.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/ioctl.h>
#include <netinet/in.h>
#include <netdb.h>
#include <fcntl.h>
#include <linux/types.h>

/* Our includes */
#include "constants.h"
#include "stampdev.h"
#include "liblnp.h"

/*********** MAIN ***********/
int stamp_fd, defcomc_fd, peer_fd;
struct in_addr* peer_net;
int peer_size;

/* Duplicate of one we have in kernel, setpeermark */
int setpeerstamp(unsigned int peer, char* buffer)
{
  struct stampdev d;
  d.peer = peer;
  d.legit = (int) *buffer;
  d.monitor = (int) *(buffer+sizeof(d.legit));
  return ioctl(stamp_fd, DIO_SETPEERMARK, &d);
}

/* Duplicate of one we have in kernel, setpeermark */
int setmystamp(int legit, int monitor)
{
  struct stampdev d;
  d.legit = legit;
  d.monitor = monitor;
  printf("Setting legit %d\nSetting monitor %d\n",d.legit,d.monitor);
  fflush(stdout);
  return ioctl(stamp_fd, DIO_SETMYMARK, &d);
}

/*
int get_info(__u32 *peer)
{
  struct stampdev d;
  ioctl(stamp_fd, DIO_CHILD_DISCOVERED, &d);
  /* error check? */
/*
  *peer = d.peer;
  return 0; /* no error */
/*
}
*/

void handle_signal(int signal)
{
  exit(0);
}

/* Gets current stamp number sent by neighbor over UDP */
void handle_stamp(const unsigned char* buffer, int buflen, struct sockaddr_in *neigh_addr)
{
  printf("%s : %d\n",inet_ntoa(neigh_addr->sin_addr), *buffer);
  setpeerstamp((unsigned int) neigh_addr->sin_addr.s_addr, buffer);
}

void stampclient()
{
  defcom_set_handler(0, handle_stamp);

  signal(SIGINT, handle_signal);

  while(TRUE){
    sleep(0xff);
  }
}

/* Tell application that a peer neighbor is a child for a
  victim-rooted traffic tree*/
/*
void get_kernel_info()
{
  while (TRUE)
    {
      __u32 peer; /* IP address */
/*
      getinfo(&peer);
      sleep(1);
    }
}
*/

/* Main program */
int main(int argc, char** argv)
{
  int i, mark, legit, monitor;
  pthread_t threadp, threadgt, threadrt, threadc;
  struct in_addr to_addr;
  char buffer[80];

  /* Initialize RNG */
  srand(time(0));

  /*  
  if (argc <= 1)
    {
      printf("Incorrect usage: ./exchange_stamps ip_addr\n");
      return -1;
    }

  inet_aton(argv[1], &to_addr);
  */  

  stamp_fd = open("/dev/stamp",O_RDONLY);
  if (stamp_fd < 0) {
     fprintf(stderr,"Could not open stamp device\n");
     exit(1);
  }

  defcomc_fd = open("/dev/defcomc",O_RDONLY);
  if (defcomc_fd < 0) {
    fprintf(stderr,"Could not open defcomc device\n");
    exit(1);
  }

  peer_fd = open(".peer",O_RDONLY);
  if (peer_fd < 0) {
    fprintf(stderr,"Could not open .peer config file\n");
    exit(1);
  }

  peer_size = atoi(fgets(buffer, 80, peer_fd));
  peer_net = malloc(sizeof(struct in_addr)*peer_size);
  
  for(i=0; i < peer_size; i++)
    inet_aton(fgets(buffer, 80, peer_fd), peer_net+i);

  printf("no seg inet_addr\n");

  defcom_init(0);

  printf("no seg init\n");

  /* Start a listening and a sending thread for peer
     
   */
  pthread_create(&threadp, NULL, (void*)stampclient, NULL); 	
  //  pthread_create(&threadrt, NULL, (void*)get_kernel_info, NULL); 	
  // pthread_join(threadp,NULL);

  while(TRUE)
    {
      printf("Enter stamps\n");
      scanf("%d %d",&legit,&monitor);
      printf("Legit is %d\nMonitor is %d\n",legit,monitor);
      strncpy(buffer,(const char *)legit, sizeof(legit));
      strncpy(buffer+sizeof(legit),(const char *)monitor, sizeof(monitor));

      /* Tell our peer neighbor our new stamp */
      for (i=0; i < peer_size; i++)
	defcom_sendpkt(buffer,(sizeof(legit)+sizeof(monitor)),peer_net[i]);

      /* Is there an delay or waiting for an acknowledgement here? */
      setmystamp(legit,monitor);
      sleep(1);
    }
  return 0;
}






