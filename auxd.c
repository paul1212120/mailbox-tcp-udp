#include "structuri.h"
#include "client.h"
#include "aux.h"

extern unsigned int nr_clienti;
extern struct client clienti[];

int pornire_server(uint16_t port, unsigned int *udp_sock, unsigned int *tcp_sock) {
    struct sockaddr_in adresa_sock;
    adresa_sock.sin_family = AF_INET;
    adresa_sock.sin_port = htons(port);  

    if((*tcp_sock = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        fprintf(stderr, "eroare socket");
        close(*udp_sock);
        return -1;
    }

    if((*udp_sock = socket(AF_INET, SOCK_DGRAM, 0)) == -1) {
        fprintf(stderr, "eroare socket");
        return -1;
    }
    
    if(setvbuf(stdout, NULL, _IONBF, BUFSIZ) == -1) {
        fprintf(stderr, "dezactivare buffering nereusita");
        return -1;
    }

    unsigned int nagle = 1;
    if(setsockopt(*tcp_sock, IPPROTO_TCP, TCP_NODELAY, &nagle, sizeof(int)) == -1) {
        fprintf(stderr, "dezactivare nagle nereusita");
        close(*udp_sock);
        close(*tcp_sock);
        return -1;
    }

    if(bind(*tcp_sock, &adresa_sock, sizeof(struct sockaddr_in)) == -1) {
        fprintf(stderr, "bind nereusit");
        close(*udp_sock);
        close(*tcp_sock);
        return -1;
    }
    
    if(bind(*udp_sock, &adresa_sock, sizeof(struct sockaddr_in)) == -1) {
        fprintf(stderr, "bind nereusit");
        close(*udp_sock);
        close(*tcp_sock);
        return -1;
    }

    if(listen(*tcp_sock, 10) == -1) {
        fprintf(stderr, "conexiuni neacceptate");
        close(*udp_sock);
        close(*tcp_sock);
        return -1;
    }

    return 0;
}

int verificare_clienti(unsigned int tcp_sock, struct pollfd *poll_fds, unsigned int *nr_fd) {
    unsigned char id[ID];    
    struct sockaddr_in adresa_sock;
    unsigned int adresa_len = sizeof(adresa_sock), abonat_topic = 0, dezabonat = 0;

    if(setvbuf(stdout, NULL, _IONBF, BUFSIZ) == -1) {
        fprintf(stderr, "dezactivare buffering nereusita");
        return -1;
    }

    unsigned int client = accept(tcp_sock, &adresa_sock, &adresa_len);
    if(client == -1) {
        fprintf(stderr, "eroare primire client");
        return *nr_fd;
    }

    if(recv(client, id, ID, 0) == -1) {
        fprintf(stderr, "eroare primire id client");
        close(client);
        return *nr_fd;
    }

    struct client *exista_client = exista_id(id);  
    if(exista_client != NULL)
        if(exista_client->activ == 1) abonat_topic = 1;
        else dezabonat = 1;

    if(exista_client == NULL || dezabonat == 1) {
        poll_fds[*nr_fd].events = POLLIN;
        poll_fds[*nr_fd].fd = client;
        (*nr_fd)++;
    
        if(exista_client == NULL) client_nou(id, client);
        else {
            exista_client->fd = client;            
            exista_client->activ = 1;
        }
    
        printf("New client %s connected from %s:%hu.\n", id, inet_ntoa(adresa_sock.sin_addr), ntohs(adresa_sock.sin_port));
    
        if(dezabonat == 1) primire_mesaj_dezabonat(exista_client);

    } else if(abonat_topic == 1) {
        printf("Client %s already connected.\n", id);
    
        if(close(client) == -1) {
            fprintf(stderr, "eroare inchidere conexiune");
            return *nr_fd;
        }
    }
    
    return *nr_fd;
}

void trimitere_mesaj(unsigned int udp_sock) {
    struct mesaj msj;    
    unsigned char continut[100];    
    struct tcp trimis;    
    struct udp *primit;
    struct sockaddr_in adresa_sock;
    unsigned int i, nr_topic, adresa_len = sizeof(adresa_sock);

    if(recvfrom(udp_sock, continut, sizeof(continut), 0, &adresa_sock, &adresa_len) == -1) {
        fprintf(stderr, "continut neprimit");
        return;
    }
    
    primit = continut;

    strncpy(msj.topic, primit->topic, TOPIC_LEN);
    memcpy(msj.continut, primit->continut, CONTINUT);
    strncpy(msj.ip, inet_ntoa(adresa_sock.sin_addr), IP);
    msj.tip = primit->tip;
    msj.port = ntohs(adresa_sock.sin_port);

    memcpy(trimis.msj, &msj, sizeof(msj));    
    trimis.tip = 3;
    trimis.lungime = sizeof(msj);

    for(i = 0; i < nr_clienti; i++) {
        struct client *c = &clienti[i];
        nr_topic = exista_topic(&clienti[i], primit->topic);
        if(nr_topic == -1) continue;

        if(c->activ) {
            if(send(c->fd, &trimis, sizeof(trimis), 0) == -1) {
                fprintf(stderr, "mesaj netrimis");
                return;
            }
            continue;
        }

        if(c->nr_topic[nr_topic].msj_dezabonat) c->mesaje[c->mesaje_len++] = trimis;
    }
}

void abonare_dezabonare(struct client *exista_client, struct tcp *trimis) {
    unsigned char topic[TOPIC_LEN];
    unsigned int msj_dezabonat, nr_topic, i, lungime;

    switch(trimis->tip) {
        case 1: {
            strncpy(topic, trimis->msj, TOPIC_LEN);
            strncpy(&msj_dezabonat, trimis->msj + TOPIC_LEN, sizeof(int));

            if(exista_topic(exista_client, topic) == -1) {
                nr_topic = exista_client->topics_len;
                strncpy(exista_client->nr_topic[nr_topic].nume_topic, topic, TOPIC_LEN);
                exista_client->nr_topic[nr_topic].msj_dezabonat = msj_dezabonat;
                exista_client->topics_len += 1;
            }
            break;
        }

        case 2: {
            strncpy(topic, trimis->msj, TOPIC_LEN);
            nr_topic = exista_topic(exista_client, topic);

            if(nr_topic != -1) {
                lungime = exista_client->topics_len - 1;
                for(i = nr_topic; i < lungime; i++) exista_client->nr_topic[i] = exista_client->nr_topic[i + 1];
                exista_client->topics_len -= 1;
            }
            break;
        }

        default: break;
    }
}

int deconectare_client(struct client *exista_client, unsigned int fd, struct pollfd *poll_fds, unsigned int *nr_fd) {
    unsigned int i;
    printf("Client %s disconnected.\n", exista_client->id);
    exista_client->activ = 0;
    if(close(exista_client->fd) == -1) {
        fprintf(stderr, "eroare inchidere");
        return *nr_fd;
    }

    for(i = fd; i < *nr_fd - 1; i++) poll_fds[i] = poll_fds[i + 1];
    (*nr_fd)--;
    
    return *nr_fd;
}

int verificare_mesaj(unsigned int fd, struct pollfd *poll_fds, unsigned int *nr_fd) {
    struct tcp trimis;
    struct client *exista_client = exista_fd(poll_fds[fd].fd);
    
    if(exista_client == NULL) return *nr_fd;

    if(recv(poll_fds[fd].fd, &trimis, sizeof(struct tcp), 0) == 0) return deconectare_client(exista_client, fd, poll_fds, nr_fd);

    abonare_dezabonare(exista_client, &trimis);
    
    return *nr_fd;
}

void deconectare_clienti() {
    unsigned int i;
    for(i = 0; i < nr_clienti; i++)
        if(clienti[i].activ == 1)
            if(close(clienti[i].fd) == -1) {
                fprintf(stderr, "eroare inchidere");
                return;
            }
}