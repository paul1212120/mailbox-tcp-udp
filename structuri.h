#ifndef STRUCTURI_H
#define STRUCTURI_H

#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/select.h>
#include <arpa/inet.h>
#include <netinet/tcp.h>
#include <unistd.h>
#include <poll.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>
#define TOPIC_LEN 50
#define CONTINUT 1500
#define ID 10
#define MESAJE 100
#define IP 16

struct mesaj {
  unsigned char topic[TOPIC_LEN];
  unsigned char tip;
  unsigned char continut[CONTINUT];  
  unsigned char ip[IP];
  uint16_t port;
};

struct tcp {
  unsigned char msj[CONTINUT + TOPIC_LEN];  
  unsigned char topic[TOPIC_LEN];
  unsigned char tip;
  unsigned char continut[CONTINUT];
  unsigned int lungime;   
};

struct udp {
  unsigned char topic[TOPIC_LEN];          
  unsigned char tip;
  unsigned char continut[CONTINUT];
  unsigned int lungime;
};

struct client {
  unsigned char id[ID];  
  unsigned int activ;
  unsigned int stare_abonat;
  struct {
      unsigned char nume_topic[TOPIC_LEN];
      unsigned int msj_dezabonat;
      unsigned int lungime;
  }nr_topic[TOPIC_LEN];
  unsigned int topics_len;  
  unsigned int fd;
  struct tcp mesaje[MESAJE];
  unsigned int mesaje_len;  
};

#endif