#include "structuri.h"
#include "client.h"

unsigned int nr_clienti = 0;
struct client clienti[10];

void client_nou(unsigned char id[ID], unsigned int fd) {
    strncpy(clienti[nr_clienti].id, id, ID);
    clienti[nr_clienti].activ = 1;
    clienti[nr_clienti].topics_len = 0;
    clienti[nr_clienti].fd = fd;
    clienti[nr_clienti].mesaje_len = 0;
 
    nr_clienti++;
}

int exista_topic(struct client *client, unsigned char topic[TOPIC_LEN]) {
    int i;
    for(i = 0; i < client->topics_len; i++)
        if(strncmp(client->nr_topic[i].nume_topic, topic, TOPIC_LEN) == 0) return i;
    return -1;
}

struct client* exista_id(unsigned char id[ID]) {
    int i;
    for(i = 0; i < nr_clienti; i++)
        if(strncmp(clienti[i].id, id, ID) == 0) return &clienti[i];
    return NULL;
}

void primire_mesaj_dezabonat(struct client *client) {
    int i;
    for(i = 0; i < client->mesaje_len; i++)
        if(send(client->fd, &client->mesaje[i], sizeof(struct tcp), 0) == -1) {
            fprintf(stderr, "mesaj netrimis");
            break;
        }
}

struct client* exista_fd(unsigned int fd) {
    for(struct client *c = clienti; c < clienti + nr_clienti; c++)
        if(c->fd == fd) return c;
    return NULL;
}