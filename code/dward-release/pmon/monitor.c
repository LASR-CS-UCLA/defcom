#include <stdio.h>
#include <math.h>
#include <asm/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <time.h>
#include <unistd.h>
#include <sys/timex.h>
#include <sys/timeb.h>

#include "flow_stats.h"
#include "conn_stats.h"
#include "ID.h"

int monmemory = 0;
long packets;

extern struct hash_table* ConnHash;

/* Replay flag */
extern int REPLAY;

/* Debug file for monitor statistics */
FILE* mondebug;

/* Debug flag */
extern int DEBUG;

/* Statistics flag */
extern int STATS;

/* Current time */
extern long timenow;

int forwarded = 0;

struct timeval tv, pv;

extern __u32 LOCAL_ADDRESS;
extern int LOCAL_MASK;

/* Observes every packet that libpcap utility detected and uses
   it to update statistics */
void report_monitor(double curtime, char* source, int sport, 
		    char* destination, int dport, int length, int protocol, int tos)
{
  __u32 temp;
   temp = ((__u32)(~0)) << (__u32)(LOCAL_MASK);
   if (((ntohl(inet_addr(destination)) & temp) 
       != (ntohl(LOCAL_ADDRESS) & temp))
      && ((ntohl(inet_addr(source)) & temp) 
	  == (ntohl(LOCAL_ADDRESS) & temp)))
        {
	  if ((forwarded % 1000) == 0)
	    {
	      double val;
	      gettimeofday(&tv,0);
	      val = tv.tv_sec +(double)tv.tv_usec/1000000 - pv.tv_sec - (double)pv.tv_usec/1000000;
	      /* printf("%lf %ld\n",val,ConnHash->filled); */
	      fflush(stdout);
	      pv = tv;
	    }
	  forwarded++;
	  /* outgoing packet, source is local address and destination
	     is foreign address */
	  if (TRUE)//find_id(source,sport,destination,dport,id) == NOT_FOUND)
	    {
	      int class = 
		update_conn(source,destination,sport,dport,OUT,
			    length,protocol);
	      update_flow(destination,OUT,length, protocol, tos, class);
	      if (REPLAY)
		{
		  if (packets % 100 == 0)
		    {
		      fprintf(mondebug,"%ld %ld\n",timenow,++packets);
		      fflush(mondebug);
		    }
		  else
		    packets ++;
		}
	      if (DEBUG > 1)
		{
		  fprintf(mondebug,
			  "%ld %f Packet from %s %d to %s %d length %d\n",
			  timenow, curtime, source, sport, destination, dport, length);
		  fflush(mondebug);
		}

	    }
	}
  else if 
    (((ntohl(inet_addr(destination)) & temp) 
      == (ntohl(LOCAL_ADDRESS) & temp))
      && ((ntohl(inet_addr(source)) & temp) 
	  != (ntohl(LOCAL_ADDRESS) & temp)))
        {  
	  if ((forwarded % 1000) == 0)
	    {
	      double val;
	      gettimeofday(&tv,0);
	      val = tv.tv_sec +(double)tv.tv_usec/1000000 - pv.tv_sec - (double)pv.tv_usec/1000000;
	      /* printf("%lf %ld\n",val,ConnHash->filled);*/
	      fflush(stdout);
	      pv = tv;
	    }
	  forwarded++;
	  /* incoming packet, source is foreing address and destination
	     is local address */
	  if (TRUE)//find_id(destination,dport,source,sport,id) == NOT_FOUND)
	    {
	      int class = 
		update_conn(destination,source,dport,sport,IN,length,protocol);
	      update_flow(source,IN,length,protocol, tos, class);
	      if (REPLAY)
		{
		  if (packets % 100 == 0)
		    {
		      fprintf(mondebug,"%ld %ld\n",timenow,++packets);
		      fflush(mondebug);
		    }
		  else
		    packets ++;
		}
	      else if (DEBUG > 1)
		{
		  fprintf(mondebug,
			  "%ld %f Packet from %s %d to %s %d length %d\n",
			  timenow, curtime, source, sport, destination, dport, length);
		  fflush(mondebug);
		}
	    } 
	}
}


























