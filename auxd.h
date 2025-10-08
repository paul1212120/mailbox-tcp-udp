#ifndef AUX_H
#define AUX_H

#include "structuri.h"
#include "client.h"

int pornire_server(uint16_t port, unsigned int *udp_sock, unsigned int *tcp_sock);

int verificare_clienti(unsigned int tcp_sock, struct pollfd *poll_fds, unsigned int *nr_fd);

void trimitere_mesaj(unsigned int udp_sock);

void abonare_dezabonare(struct client *exista_client, struct tcp *trimis);

int deconectare_client(struct client *exista_client, unsigned int fd, struct pollfd *poll_fds, unsigned int *nr_fd);

int verificare_mesaj(unsigned int fd, struct pollfd *poll_fds, unsigned int *nr_fd);

void deconectare_clienti();

#endif