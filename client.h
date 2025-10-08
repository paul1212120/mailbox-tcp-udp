#ifndef CLIENT_H
#define CLIENT_H

#include "structuri.h"

void client_nou(unsigned char id[ID], unsigned int fd);

int exista_topic(struct client *client, unsigned char topic[TOPIC_LEN]);

struct client* exista_id(unsigned char id[ID]);

void primire_mesaj_dezabonat(struct client *client);

struct client* exista_fd(unsigned int fd);

#endif