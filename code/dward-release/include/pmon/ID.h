#ifndef __ID_H
#define __ID_H

/* Packet ID record */
struct ID_key{
  unsigned int localIP;
  unsigned int foreignIP;
  unsigned short localport;
  unsigned short foreignport;
  int id;
};

struct ID_stats{
  double timestamp;
};

/* Hash related functions */
int id_clean(struct ID_stats*);
int id_compare(struct ID_key*, struct ID_key*);
unsigned long id_hash1(struct ID_key*, unsigned long);
unsigned long id_hash2(struct ID_key*, unsigned long);
void clean_id_hash();
long find_id(char*, int, char*, int, int);
long insert_id(char*, int, char*, int, int, double);
void idhash_cleanup(int);
void initialize_ids(void);

#endif
