/* System includes */
/* Source file: application/main.c */
#include <time.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>
#include <signal.h>
#include <pthread.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/stat.h>
#include <sys/ioctl.h>
#include <fcntl.h>
#include <linux/types.h>

/* Our includes */
#include "constants.h"
#include "stampdev.h"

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


/* Main program */
int main(int argc, char** argv)
{
  int i, mark;
  pthread_t threadp, threadgt, threadrt, threadc;
  /* Initialize RNG */
  srand(time(0));

  
  stamp_fd = open("/dev/stamp",O_RDONLY);
  if (stamp_fd < 0) {
     fprintf(stderr,"Could not open stamp device\n");
     exit(1);
  }

  /* Start a listening and a sending thread for peer
     
   */
  /*
    pthread_create(&threadp, NULL, (void*)process, NULL); 	
    pthread_join(threadp,NULL);
  */
  while(TRUE)
    {
      printf("Enter stamp\n");
      scanf("%d",&mark);
      printf("Mark is %d\n",mark);
      setmystamp(mark);
    }
  return 0;
}






