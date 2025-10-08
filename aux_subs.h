#ifndef SUBSCRIBER_H
#define SUBSCRIBER_H

#include "structuri.h"

int citire_tastatura(int argc, char *argv[], unsigned char *id, unsigned char *ip, uint16_t *port);

int pornire_conexiune(unsigned char *ip, uint16_t port, unsigned char *id);

void trimitere_mesaj(struct mesaj *msj);

int procesare_mesaj(unsigned int sock);

int abonare(unsigned int sock, unsigned char *topic, unsigned int msj_dezabonat);

int dezabonare(unsigned int sock, unsigned char *topic);

int citire_comanda(unsigned int sock);

#endif