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
int stamp_fd;

/* Duplicate of one we have in kernel, setpeermark */
int setpeerstamp(unsigned int peer, int mark)
{
  struct stampdev d;
  d.peer = peer;
  d.mark = mark;
  return ioctl(stamp_fd, DIO_SETPEERMARK, &d);
}

/* Duplicate of one we have in kernel, setpeermark */
int setmystamp(int mark)
{
  struct stampdev d;
  d.mark = mark;
  printf("Setting mark %d\n",d.mark);
  fflush(stdout);
  return ioctl(stamp_fd, DIO_SETMYMARK, &d);
}

int get_info(__u32 *peer)
{
  struct stampdev d;
  ioctl(stamp_fd, DIO_CHILD_DISCOVERED, &d);
  /* error check? */
  *peer = d.peer;
  return 0; /* no error */
}

void handle_signal(int signal)
{
  exit(0);
}

/* Gets current stamp number sent by neighbor over UDP */
void handle_stamp(const unsigned char* buffer, int buflen, struct sockaddr_in *neigh_addr)
{
  printf("%s : %d\n",inet_ntoa(neigh_addr->sin_addr), *buffer);
  setpeerstamp((unsigned int) neigh_addr->sin_addr.s_addr, (int) *buffer);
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
void get_kernal_info()
{
  while (TRUE)
    {
      __u32 peer; /* IP address */
      getinfo(&peer);
      sleep(1);
    }
}

/* Main program */
int main(int argc, char** argv)
{
  int i, mark, fd;
  pthread_t threadp, threadgt, threadrt, threadc;
  struct in_addr to_addr;

  /* Initialize RNG */
  srand(time(0));
  
  if (argc <= 1)
    {
      printf("Incorrect usage: ./exchange_stamps ip_addr\n");
      return -1;
    }

  inet_aton(argv[1], &to_addr);
  
  stamp_fd = open("/dev/stamp",O_RDONLY);
  if (stamp_fd < 0) {
     fprintf(stderr,"Could not open stamp device\n");
     exit(1);
  }

  printf("no seg inet_addr\n");

  defcom_init(0);

  printf("no seg init\n");

  /* Start a listening and a sending thread for peer
     
   */
  pthread_create(&threadp, NULL, (void*)stampclient, NULL); 	
  pthread_create(&threadrt, NULL, (void*)get_rate_limit, NULL); 	
  // pthread_join(threadp,NULL);

  fd = 

  while(TRUE)
    {
      printf("Enter stamp\n");
      scanf("%d",&mark);
      printf("Mark is %d\n",mark);
      /* Tell our peer neighbor our new stamp */
      defcom_sendpkt(&mark,sizeof(mark),to_addr);
      /* Is there an delay or waiting for an acknowledgement here? */
      setmystamp(mark);
      sleep(1);
    }
  return 0;
}






