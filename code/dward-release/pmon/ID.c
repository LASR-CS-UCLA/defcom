#include <pthread.h>
#include <unistd.h>
#include <sys/timeb.h>
#include <time.h>
#include <signal.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#include "hash.h"
#include "constants.h"
#include "ID.h"
#include "dward.config"

extern int monmemory;

/* Hash of recently seen ID's */
struct hash_table* IDHash;

/* Some thread related variables */
pthread_mutex_t id_mutex = PTHREAD_MUTEX_INITIALIZER; 

/* Hash related functions we need to define */
int id_clean(struct ID_stats* data)
{
  /* This will never be used */
  return 0;
}

int id_compare(struct ID_key* k1, struct ID_key* k2)
{
  if (k1 == NULL || k2 == NULL)
    return FALSE;
  if (k1->localIP == k2->localIP &&
      k1->foreignIP == k2->foreignIP &&
      k1->localport == k2->localport &&
      k1->foreignport == k2->foreignport &&
      k1->id == k2->id)
    return 1;
  else
    return 0;
}

unsigned long id_hash1(struct ID_key* k, unsigned long size)
{
  return (k->localIP % size + k->foreignIP % size 
	  + k->localport + k->foreignport + k->id % size) % size;
}

unsigned long id_hash2(struct ID_key* k, unsigned long size)
{
  return (1+(k->localIP % size + k->foreignIP % size 
	     + k->localport + k->foreignport + k->id % size))%(size-1);
}

/* Periodically expell stale entries */
void clean_id_hash()
{
  struct timeb* tm = (struct timeb*)malloc(sizeof(struct timeb));
  int i;
  double curtime;
  monmemory += sizeof(struct timeb);

  /* Infinite loop */
  while(TRUE)
    {
      /* Every ID_CLEAN_CHECK seconds */
      sleep(ID_CLEAN_CHECK);
      
      /* Obtain exclusive access to id hash */
      pthread_mutex_lock(&id_mutex);
      
      if (IDHash->filled == 0)
	{
	  /* If hash is empty, continue */
	  pthread_mutex_unlock(&id_mutex);
	  continue;
	}
      /* Forbid rehashing */
      IDHash->no_rehash = TRUE;
      
      /* For every entry in hash */
      for (i=0;i<IDHash->size;i++)
	{	
	  ftime(tm);
	  curtime = tm->time + (double)tm->millitm/1000;
	  /* If there is some data */
	  if (IDHash->entries[i].state == VALID)
	    {
	      /* Check if entry is stale and can be deleted */
	      if (((struct ID_stats*)(IDHash->entries[i].data))
		  ->timestamp - curtime >= ID_HASH_PURGE_INT)
		delete(IDHash->entries[i].key,IDHash);
	    }
	}
      /* enable rehashing */
      IDHash->no_rehash = FALSE;
      /* check if we need to rehash */
      check_rehash(IDHash);
      /* Release exclusive access to hash */
      pthread_mutex_unlock(&id_mutex); 
    }
  /* We should do free(tm) here but since the loop is infinite 
     there is no need for that */
}

long find_id(char* source, int sport, char* destination, 
	     int dport, int id)
{
  struct ID_key key;
  unsigned long index;
  key.localIP = inet_addr(source);
  key.localport = sport;
  key.foreignIP = inet_addr(destination);
  key.foreignport = dport;
  key.id = id;

  /* Obtain exclusive access to id hash */
  pthread_mutex_lock(&id_mutex);
  index = find(&key,IDHash);
  /* Release exclusive access */
  pthread_mutex_unlock(&id_mutex);
  return index;
}


long insert_id(char* source, int sport, char* destination, 
	     int dport, int id, double timestamp)
{
  struct ID_key key;
  struct ID_stats data;
  unsigned long index;
  key.localIP = inet_addr(source);
  key.localport = sport;
  key.foreignIP = inet_addr(destination); 
  key.foreignport = dport;
  key.id = id;
  data.timestamp = timestamp;

  /* Obtain exclusive access to id hash */
  pthread_mutex_lock(&id_mutex);
  index = insert(&key,IDHash,&data,sizeof(struct ID_stats));
  /* Release exclusive access */
  pthread_mutex_unlock(&id_mutex);
  return index;
}

void idhash_cleanup(int signo)
{
  free(IDHash->entries);
  free(IDHash);
}

/* Initializing id statistics hash */
void initialize_ids()
{
  create_hash(&IDHash, START_ID_HASH_SIZE, MIN_ID_HASH_SIZE,
	      MAX_ID_HASH_SIZE, ID_REHASH_LOAD_FACTOR_HIGH, 
	      ID_REHASH_LOAD_FACTOR_LOW,  
	      sizeof(struct ID_key),
	      (int (*)(void*))id_clean, 
	      (int (*)(void*,void*))id_compare, 
	      (unsigned long (*)(void*,unsigned long))id_hash1,
	      (unsigned long (*)(void*,unsigned long))id_hash2);

  // (void)signal(SIGTERM, idhash_cleanup);
  //(void)signal(SIGINT, idhash_cleanup);
}




