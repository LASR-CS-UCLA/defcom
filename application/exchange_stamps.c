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
int stamp_fd, defcomc_fd;
FILE* log_fs;

int peer_size;
struct in_addr peer_net[MAX_NEIGHBORS];

void stamp_client();

/**
 * Global table of peers and known stamps, known children 
 **/
struct childs g_peers[2];

/**
 * In the alteration between g_peers[0] and g_peers[1] this tells us
 * which one is current, and which one was the "last" version. 
 **/
int g_cur_tab=0;
int g_gui_seqno=0;

struct in_addr g_my_ip;
struct in_addr g_gui_addr;
struct in_addr g_loopback;

/**
 * This should eventually be an array or dynamic data structure.  Yes,
 * this information should be stored in
 * g_peers[g_cur_tab].victims.vaddr.  But that data is really stored
 * in the kernel table.  The kernel table is read by this application
 * once per second.  In order to prevent attack alert alarms from
 * looping in the peer overlay network, we need to know about victims
 * for whom we've received an alarm right away, not within the next
 * second.  
 **/
struct in_addr g_victim;

char* ntoa(__u32 address)
{
  struct in_addr in;
  in.s_addr = address;
  return inet_ntoa(in);
}

/**
 * Converts an IP address, say for example 131.179.188.108 to 8, the
 * name of the machine, and used as a unique ID for the GUI.  (Each
 * machine has multiple IP addresses, one for each port.)
 **/
int getid(__u32 address)
{
  return (ntohl(address) % 256) - 100;
}

/**
 * Tells the kernel module to update it's table entry for the legit
 * and monitored stamps for a particular neighbor peer.  The stamps
 * are pulled out of the control packet payload, which is passed to
 * this function as a buffer.
 *
 * Corresponds to the function we have in the kernel, setpeermark.
 *
 * @param peer IP addrees of peer
 *
 * @param buffer payload of a "my new stamps" control message packet
 * from a neighbor peer.  The payload contains the legitimate
 * (e.g. "approved") stamp, followed by the monitored stamp.
 **/
int set_peer_stamp(unsigned int peer, unsigned char * buffer)
{
  struct stampdev d;

  d.peer = peer;
  d.legit = (int) *buffer;
  d.monitor = (int) *(buffer+sizeof(d.legit));
  return ioctl(stamp_fd, DIO_SETPEERMARK, &d);
}

/**
 * Called when you receive a control message from your parent that you
 * need to reset your bandwidth.
 **/
int set_my_rl(unsigned int peer, unsigned char * buffer)
{
  struct stampdev d;
  d.victim = *((in_addr_t *) (buffer+1));
  d.pppv.bw = *((int *) (buffer+1+sizeof(unsigned int)));
  /*
  int i;
  */
  char gui_pld[100];
  int pkt_size;

  /* Populate a gui packet payload: rate-limit applied */
  pkt_size = sprintf(gui_pld, "2 %d", getid(g_my_ip.s_addr));
  pkt_size+=sprintf(gui_pld+pkt_size, " %d %d %d,", getid(d.victim),
		    d.pppv.bw, g_gui_seqno++);
  
  printf("Sending rate-limit packet to GUI:\n%s\n", gui_pld);
  defcom_sendpkt(gui_pld, pkt_size, g_gui_addr, 1);

  /* Send to all children a proportion of your available bandwidth */
  /* For now, wait until every second to do this kind of thing, see
   * tell_children_rl()
  for(i=0; i<peer_size; i++)
    if(g_peers[g_cur_tab].peers[i].pppv.relation == CHILD)
      defcom_sendpkt(buffer,
		     (sizeof(char)+sizeof(unsigned int)+sizeof(int)),
		     peer_net[i], 0);
  */

  /* Tell kernel module that we have a new bandwidth limit */    
  return ioctl(stamp_fd, DIO_SETVICTIM, &d);
}

/**
 * Send any type of control message to every other peer neighbor.
 * 
 * @param skip_peer is a peer who should not receive a message,
 *                  typically the source of the message. Set to 0 to
 *                  send to all.
 * 
 **/
void flood_msg(unsigned int skip_peer, unsigned char *buffer, int bufsize)
{
  int i;
  
  /* send all peers, except the peer who sent you the message, an
   * attack signal with victim IP address */
  for(i=0; i<peer_size; i++)
    {
      if(skip_peer==0 || peer_net[i].s_addr != skip_peer)
	{
	  defcom_sendpkt(buffer,
			 bufsize,
			 peer_net[i], 0);
	  printf("Sending a flooded message to peer %s\n",
		 ntoa(peer_net[i].s_addr));
	}
    }
}

/**
 * If an attack signal is received, send messages out to children in
 * victim- rooted traffic tree. If no children, start rate-limiting of
 * suspicious traffic. 
 **/
int signal_attack(unsigned int peer, unsigned char * buffer)
{
  struct stampdev d;
  d.victim = *((in_addr_t *) (buffer+1));
  d.pppv.bw = *((int *) (buffer+1+sizeof(unsigned int)));
  char gui_pld[100];
  int pkt_size;
  int seen_before=0;

  /* The next simple step is to check if we already know about this
     attack.  If we do, don't forward.  Note this code currently only
     works for one attack at a time. */
  if (g_victim.s_addr == 0)
    g_victim.s_addr = d.victim;
  else
    if (g_victim.s_addr == d.victim)
      {
	printf("Dropping attack detected packet that we've already seen.\n");
	seen_before=1;
      }

  if (!seen_before)
    {
      /* Populate a gui packet payload: attack detected */
      pkt_size = sprintf(gui_pld, "1 %d", getid(g_my_ip.s_addr));
      pkt_size+=sprintf(gui_pld+pkt_size, " %d %d,", getid(d.victim),
			g_gui_seqno++);

      printf("Sending attack detected packet to GUI:\n%s\n", gui_pld);
      defcom_sendpkt(gui_pld, pkt_size, g_gui_addr, 1);

      /* Populate a gui packet payload: rate-limit applied */
      pkt_size = sprintf(gui_pld, "2 %d", getid(g_my_ip.s_addr));
      pkt_size+=sprintf(gui_pld+pkt_size, " %d %d %d,", getid(d.victim),
			d.pppv.bw, g_gui_seqno++);

      printf("Sending rate-limit packet to GUI:\n%s\n", gui_pld);
      defcom_sendpkt(gui_pld, pkt_size, g_gui_addr, 1);


      /* If co-located with D-WARD */
      if (g_peers[g_cur_tab].classifier)
	{
	  /* Populate a dward packet payload */
	  pkt_size = sprintf(gui_pld, "1 %s", ntoa(g_my_ip.s_addr));
	  pkt_size+=sprintf(gui_pld+pkt_size, " %s\n", ntoa(d.victim));
	  
	  printf("Sending attack detected packet to D-WARD:\n%s", gui_pld);
	  dward_sendpkt(gui_pld, pkt_size, g_loopback);
	}
      else
	printf("Not running with D-WARD\n");

      /* send all peers, except the peer who sent you the message, an
       * attack signal with victim IP address */
      flood_msg(peer, buffer, (sizeof(char)+sizeof(unsigned int)+sizeof(int)));

      return ioctl(stamp_fd, DIO_SETVICTIM, &d);
    }
  return 0;
}

/* Duplicate of one we have in kernel, setpeermark */
int set_my_stamp(int legit, int monitor)
{
  struct stampdev d;
  d.legit = legit;
  d.monitor = monitor;
  /*
  printf("My legit: %d My monitor: %d\n", d.legit, d.monitor);
  fflush(stdout);
  */
  return ioctl(stamp_fd, DIO_SETMYMARK, &d);
}


int get_info()
{
  /* Switch to the new table entry. */
  g_cur_tab = (g_cur_tab + 1) % 2;
  /* This actually will populate the entire table */
  ioctl(defcomc_fd, DIO_READ, &g_peers[g_cur_tab]);
  /* error check? */

  return 0; /* no error */
}

/**
 * Inform children of their rate-limits
 **/
void tell_children_rl()
{
  char buffer[100];
  struct in_addr to_addr;
  int i;
  int prev;

  prev = (g_cur_tab+1)%2;
  /* Send a packet to each child telling it its bandwidth limitation. */
  if (g_peers[g_cur_tab].victims.child_count > 0)
    {
      for (i=0; i<g_peers[g_cur_tab].count; i++)
	{
	  /* Only send messages to children if their rate-limit
             allotment has changed. */
	  if (g_peers[g_cur_tab].peers[i].pppv.relation == CHILD &&
	      g_peers[g_cur_tab].peers[i].pppv.bw !=
	      g_peers[prev].peers[i].pppv.bw)
	    {
	      buffer[0]=RLPKT;
	      /* Copy the victim's IP address into the datagram packet
		 payload */
	      to_addr.s_addr = g_peers[g_cur_tab].victims.vaddr;
	      strncpy(buffer+1, (char *) &(to_addr.s_addr), 
		      sizeof(in_addr_t));
	      /* Copy the rate-limit for that victim into the payload. */
	      strncpy(buffer+1+sizeof(unsigned int), 
		      (char *) &g_peers[g_cur_tab].peers[i].pppv.bw, 
		      sizeof(int));
	      to_addr.s_addr = g_peers[g_cur_tab].peers[i].peer;
	      defcom_sendpkt(buffer,
			     (sizeof(char)+sizeof(unsigned int)+sizeof(int)),
			     to_addr, 0);
	    }
	}
    }

}

void handle_signal(int signal)
{
  exit(0);
}

/**
 * Handles a control message UDP packet sent by a DefCOM peer neighbor.
 * Multiplexes based on message type.
 **/
void handle_stamp(const unsigned char* buffer, int buflen, 
		  struct sockaddr_in *neigh_addr)
{
  int i;
  int known=0;

  if (buffer[0] != STMPPKT)
    printf("Pkt rcvd from: %s type: %d\n", 
	   inet_ntoa(neigh_addr->sin_addr), buffer[0]);

  /* Need to check to see if we received this packet from a source on
     our peer list.  Eventually this type of checking needs to be
     enhanced to full strong cryptographic authentication. */
  for (i=0; i < peer_size; i++)
    {
      if (peer_net[i].s_addr == neigh_addr->sin_addr.s_addr)
	{
	  known=1;
	  break;
	}
    }
  if (known || 
      /* Allow Inline_Snort and FLAPPs to talk over UDP from localhost */
      neigh_addr->sin_addr.s_addr == g_loopback.s_addr)
    {
      if(buffer[0] == STMPPKT)
	set_peer_stamp((unsigned int) neigh_addr->sin_addr.s_addr,
		       (unsigned char *) (buffer+1));
      else if(buffer[0] == ATCKPKT)
	signal_attack((unsigned int) neigh_addr->sin_addr.s_addr,
		      (unsigned char *) buffer);
      else if(buffer[0] == RLPKT)
	/* Tell kernel we have a new parent & bandwidth maximum */
	set_my_rl((unsigned int) neigh_addr->sin_addr.s_addr,
		   (unsigned char *) buffer);
      else if(buffer[0] == SNORTPKT)
	; /* TODO: handle control message from Snort */
    }
  else
    {
      struct in_addr in;
      in.s_addr = neigh_addr->sin_addr.s_addr;
    printf("Packet not from known peer dropped! %s\n",
	   inet_ntoa(in));
    }
}

void log_peer_table()
{
  int i;
  struct in_addr p, v;

  fprintf(log_fs, "Number of peers       : %d\n", g_peers[g_cur_tab].count);
  fprintf(log_fs, "Unstamped packets     : %d\n", 
	  g_peers[g_cur_tab].victims.unstamp_pkt);
  v.s_addr = g_peers[g_cur_tab].victims.vaddr;
  fprintf(log_fs, "Victim address        : %s\n", inet_ntoa(v));
  fprintf(log_fs, "Received / Bandwidth Limit: %d / %d\n", 
	  g_peers[g_cur_tab].score.bytes_rcvd,
	  g_peers[g_cur_tab].victims.bw);
  fprintf(log_fs, "Legitimate: Rcvd / Allocated: %d / %d\n", 
	  g_peers[g_cur_tab].score.legit_bytes_rcvd,
	  g_peers[g_cur_tab].victims.legit_alloc);
  fprintf(log_fs, "Monitored: Rcvd / Allocated: %d / %d\n", 
	  g_peers[g_cur_tab].score.monitor_bytes_rcvd,
	  g_peers[g_cur_tab].victims.monitor_alloc);
  if (g_peers[g_cur_tab].count > 0)
    fprintf(log_fs, 
	    "         Address  LStamp  MStamp   Relat  LCount LBytes MCount MBytes   BW\n");
  for (i=0; i < g_peers[g_cur_tab].count; i++)
    {
      /* 131.131.132.132 */
      p.s_addr = g_peers[g_cur_tab].peers[i].peer;
      fprintf(log_fs, "%16s %7d %7d %7x %7x %6d %6d %6d %4d\n", 
	      inet_ntoa(p),
	      g_peers[g_cur_tab].peers[i].legit,
	      g_peers[g_cur_tab].peers[i].monitor,

	      g_peers[g_cur_tab].peers[i].pppv.relation,
	      g_peers[g_cur_tab].peers[i].pppv.leg_pkt_rcvd,
	      g_peers[g_cur_tab].peers[i].pppv.leg_bytes_rcvd,
	      g_peers[g_cur_tab].peers[i].pppv.mon_pkt_rcvd,
	      g_peers[g_cur_tab].peers[i].pppv.mon_bytes_rcvd,	      g_peers[g_cur_tab].peers[i].pppv.bw);
    }
  fflush(log_fs);
}

void send_to_flapps()
{
  //struct in_addr v;
  int traffic_detected = 0;
  char flapps_pld[500];
  int pkt_size;

  if ((g_peers[g_cur_tab].score.legit_pkts_sent > 0 ||
      g_peers[g_cur_tab].score.monitor_pkts_sent > 0) && 
      g_peers[g_cur_tab].victims.vaddr != 0)
    traffic_detected = 1;
  
  //v.s_addr = g_peers[g_cur_tab].victims.vaddr;
  //  fprintf(log_fs, "Victim address        : %s\n", inet_ntoa(v));
  pkt_size = sprintf(flapps_pld, "%d", traffic_detected);
  //pkt_size = sprintf(flapps_pld, "%s", inet_ntoa(v));
  defcom_sendpkt(flapps_pld, pkt_size, g_loopback, 1);
}

/**
 * Takes all the statistics read out of the kernel data structure and
 * bundles them up in a statistics-reporting packet sent to the GUI
 **/
void send_to_gui()
{
  int i=0;
  /* Assuming 4 bytes per int, and MAX_PEERS=4, I estimate that the
     childs struct is 136 bytes long right now.  Note this estimate is
     obsolete. */
  char gui_pld[500];
  int pkt_size;
  int prev;

  pkt_size = sprintf(gui_pld, "3 %d ", getid(g_my_ip.s_addr));
  pkt_size += sprintf(gui_pld+pkt_size, 
		      "%d %d %d %d %d %d %d %d %d %d %d %d %d %d,", 
		      /*
		      getid(g_peers[g_cur_tab].victims.vaddr),
		      */
		      10,

		      g_peers[g_cur_tab].score.good_bytes_sent,
		      g_peers[g_cur_tab].score.bad_bytes_sent,
		      g_peers[g_cur_tab].score.bytes_rcvd,

		      g_peers[g_cur_tab].score.good_pkts_sent,
		      g_peers[g_cur_tab].score.bad_pkts_sent,
		      g_peers[g_cur_tab].score.pkts_rcvd,

		      g_peers[g_cur_tab].score.legit_pkts_sent,
		      g_peers[g_cur_tab].score.monitor_pkts_sent,
		      g_peers[g_cur_tab].score.unstamp_pkts_sent,

		      g_peers[g_cur_tab].score.legit_bytes_sent,
		      g_peers[g_cur_tab].score.monitor_bytes_sent,
		      g_peers[g_cur_tab].score.unstamp_bytes_sent,

		      g_gui_seqno++);
  /*
  printf("Sending statistics packet to GUI:\n%s\n", gui_pld);
  */
  defcom_sendpkt(gui_pld, pkt_size, g_gui_addr, 1);

  prev = (g_cur_tab+1)%2;
  /* Code that looks through the kernel table data structure looking
     for declarations of child status, but only the first time. */
  for(i=0; (i < g_peers[g_cur_tab].count); i++)
    {
      if (g_peers[g_cur_tab].peers[i].pppv.relation == CHILD &&
	  g_peers[g_cur_tab].peers[i].pppv.relation !=
	  g_peers[prev].peers[i].pppv.relation)
	{
	  pkt_size = sprintf(gui_pld, "4 %d ", getid(g_my_ip.s_addr));
	  pkt_size += sprintf(gui_pld+pkt_size, "%d %d,", 
			      getid(g_peers[g_cur_tab].peers[i].peer),
			      g_gui_seqno++);
	  printf("Sending child discovery packet to GUI:\n%s\n", gui_pld);
	  defcom_sendpkt(gui_pld, pkt_size, g_gui_addr, 1);
	}
    }

  /* The following code demonstrates sending the entire table to the gui: */
  /* strncpy(buffer, (char *) &g_peers[g_cur_tab], sizeof(struct childs));
     defcom_sendpkt(buffer, sizeof(struct childs), g_gui_addr, 0); */
}

/**
 * Read the kernel's peer table with current stamps and packet statistics 
 **/
void get_kernel_info()
{
  while (TRUE)
    {
      get_info();
      tell_children_rl();
      send_to_flapps();
      send_to_gui();
      log_peer_table();
      sleep(1);
    }
}

/* Main program */
int main(int argc, char** argv)
{
  int i, legit, monitor;
  pthread_t threadp, threadrt;
  /*  pthread_t threadgt, threadc; */
  char buffer[300];
  char hostname[255];
  struct in_addr to_addr;
  int attack=0;
  int init_bw=INIT_RL; /* Initial Bandwidth for victim */
  /*  unsigned long int netof, lnaof; */
  FILE* gui_fs;
  FILE* peer_fs;

  /* Global variables initialization. */
  /* Read and set the IP address of the GUI "server" from the .gui
   * from the .gui configuration file */
  gethostname(hostname, 255);
  gui_fs = fopen(".gui","r");
  if (gui_fs == 0) {
    fprintf(stderr,"Could not open .gui config file\n");
    exit(1);
  }
  fgets(buffer, 80, gui_fs);
  fclose(gui_fs);
  inet_aton(buffer, &g_gui_addr);
  printf("GUI IP address: %s\n", inet_ntoa(g_gui_addr));

  inet_aton(LOOPBACK_ADDR, &g_loopback);
  g_victim.s_addr = 0;

  /* Initialize RNG */
  srand(time(0));

  if (argc <= 3)
    {
      printf("Usage: stampex my_ip [0 | alert_time] [0 | victim_ip]\n");
      return -1;
    }

  inet_aton(argv[1], &g_my_ip);
  printf("My IP: %s\n", inet_ntoa(g_my_ip));

  if(atoi(argv[2]) != 0)
    {
      inet_aton(argv[3], &to_addr);
      printf("Victim: %s\n", inet_ntoa(to_addr));
      attack=atoi(argv[2]);
    }

  /* Open devices for communication with kernel */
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

  /* Open the log file for debugging purposes */
  sprintf(buffer, "%s.log", hostname);
  log_fs = fopen(buffer,"w");
  if (log_fs == 0) {
    fprintf(stderr,"Could not open log file\n");
    exit(1);
  }

  /* Read in static topology */
  sprintf(buffer, "%s.peer", hostname);
  peer_fs = fopen(buffer,"r");
  if (peer_fs == 0) {
    fprintf(stderr,"Could not open .peer config file\n");
    exit(1);
  }

  fgets(buffer, 80, peer_fs);
  peer_size = atoi(buffer);
  
  for(i=0; i < peer_size; i++){
    fgets(buffer, 80, peer_fs);
    printf("%s\n",buffer);
    inet_aton(buffer, peer_net+i);
  }
  fclose(peer_fs);

  defcom_init(0);

  /* Start a listening and a sending thread for peer
     
   */
  pthread_create(&threadp, NULL, (void*)stamp_client, NULL); 	
  pthread_create(&threadrt, NULL, (void*)get_kernel_info, NULL); 	
  // pthread_join(threadp,NULL);



  while(TRUE)
    {
      legit = rand()%100+1;
      monitor = rand()%200+101;
      /* printf("My Legit Stamp: %d My Monitor Stamp: %d\n", legit, monitor);*/
      buffer[0] = STMPPKT;
      strncpy(buffer+1, (char *) &legit, sizeof(legit));
      strncpy(buffer+sizeof(legit)+1, (char *) &monitor, sizeof(monitor));

      /* Tell our peer neighbor our new stamp */
      for (i=0; i < peer_size; i++)
	defcom_sendpkt(buffer,(sizeof(legit)+sizeof(monitor)),peer_net[i], 0);

      /* Is there an delay or waiting for an acknowledgement here? */
      set_my_stamp(legit, monitor);
      //      get_info();
      sleep(4);
      if(attack==1)
	{
	  buffer[0]=ATCKPKT;
	  /* Copy the victim's IP address into the datagram packet payload */
	  strncpy(buffer+1, (char *) &(to_addr.s_addr), sizeof(in_addr_t));
	  /* Copy the initial global rate-limit for that victim into
             the payload.  For now, assume fixed maximum of 100 */
	  strncpy(buffer+1+sizeof(unsigned int), 
		  (char *) &init_bw, sizeof(int));
	  to_addr.s_addr = *((in_addr_t *) (buffer+1));
	  printf("****VICTIM MESSAGE SENT!!!!: %s\n",inet_ntoa(to_addr));
	  signal_attack(0, buffer);
	  attack = 0;
	}
      else if(attack>0)
	attack--;
    }
  return 0;
}
