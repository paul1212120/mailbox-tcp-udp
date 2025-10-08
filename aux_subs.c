#include "structuri.h"
#include "aux_subs.h"

int citire_tastatura(int argc, char *argv[], unsigned char *id, unsigned char *ip, uint16_t *port) {
    if(argc != 4) {
        fprintf(stderr, "prea multe/putine argumente");
        return -1;
    }

    if(atoi(argv[3]) == 0) {
        fprintf(stderr, "port inexistent");
        return -1;
    }

    strncpy(id, argv[1], strlen(argv[1]));
    strncpy(ip, argv[2], strlen(argv[2]));
    strncpy(port, argv[3], strlen(argv[3]));
    *port = atoi(argv[3]);
    return 0;
}

int pornire_conexiune(unsigned char *ip, uint16_t port, unsigned char *id) {
    unsigned int sock;
    struct sockaddr_in adresa_sock;
    adresa_sock.sin_family = AF_INET;
    adresa_sock.sin_port = htons(port);    
    if((sock = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        fprintf(stderr, "eroare socket");
        return -1;
    }

    if(connect(sock, &adresa_sock, sizeof(adresa_sock)) == -1) {
        fprintf(stderr, "conexiune nereusita");
        close(sock);
        return -1;
    }

    if(send(sock, id, ID, 0) == -1) {
        fprintf(stderr, "id netrimis");
        close(sock);
        return -1;
    }
    
    return sock;
}

void trimitere_mesaj(struct mesaj *msj) {
    unsigned char *tip, numar[100];
    unsigned int i;
    switch(msj->tip) {
        case 0: {
            tip = "INT";
            unsigned int val = ntohl(*((unsigned int *)(msj->continut + 1)));
            if(msj->continut[0] == 1) val = -val;
            snprintf(numar, sizeof(numar), "%d", val);
            break;
        }

        case 1: {
            tip = "SHORT_REAL";
            unsigned short val = ntohs(*((unsigned short *)msj->continut));
            double val_necesara = val / 100.0;
            snprintf(numar, sizeof(numar), "%.2f", val_necesara);
            break;
        }

        case 2: {
            tip = "FLOAT";
            double val = ntohl(*((unsigned int *)(msj->continut + 1)));
            unsigned char zecimale = msj->continut[5];

            for(i = 0; i < zecimale; i++) val /= 10.0;

            if(msj->continut[0] == 1) val = -val;

            snprintf(numar, sizeof(numar), "%.*f", zecimale, val);
            break;
        }

        case 3: {
            tip = "STRING";
            snprintf(numar, sizeof(numar), "%s", msj->continut);
            break;
        }

        default:
            fprintf(stderr, "nu exista tipul");
            return;
    }

    printf("%s:%d - %s - %s - %s\n", msj->ip, msj->port, msj->topic, tip, numar);
}

int procesare_mesaj(unsigned int sock) {
    struct tcp trimis;
    unsigned int reusit;
    
    reusit = recv(sock, &trimis, sizeof(trimis), 0);
    if(reusit > 0) trimitere_mesaj(trimis.msj);
    else if(reusit == -1) {
        fprintf(stderr, "mesaj neprimit");
        return -1;
    }
    else if(reusit == 0) {
        printf("Server closed connection.\n");
        return -1;
    }
    return 0;
}

int abonare(unsigned int sock, unsigned char *topic, unsigned int msj_dezabonat) {
    struct tcp trimis;

    strncpy(trimis.msj, topic, TOPIC_LEN);
    trimis.lungime = sizeof(topic);    
    trimis.tip = 1;

    if(send(sock, &trimis, sizeof(trimis), 0) == -1) {
        fprintf(stderr, "eroare abonare");
        return -1;
    }
    
    printf("Subscribed to topic.\n");
    return 0;
}

int dezabonare(unsigned int sock, unsigned char *topic) {
    struct tcp trimis;
    
    strncpy(trimis.msj, topic, TOPIC_LEN);
    trimis.lungime = sizeof(topic);    
    trimis.tip = 2;

    if(send(sock, &trimis, sizeof(trimis), 0) == -1) {
        fprintf(stderr, "eroare dezabonare");
        return -1;
    }
    
    printf("Unsubscribed from topic.\n");
    return 0;
}

int citire_comanda(unsigned int sock) {
    unsigned char continut[50 + 1 + 1500], topic[TOPIC_LEN], comanda[12];
    unsigned int msj_dezabonat;

    if(fgets(continut, 1550, stdin) == NULL) return 0;

    if(strncmp(continut, "subscribe", 9) == 0) {
        sscanf(continut, "%s %s %d", comanda, topic, &msj_dezabonat);
        if(abonare(sock, topic, msj_dezabonat) == -1) return -1;

        return 0;
    }
    else if(strncmp(continut, "unsubscribe", 11) == 0) {
        sscanf(continut, "%s %s", comanda, topic);
        if(dezabonare(sock, topic) == -1) return -1;

        return 0;
    }
    else if(strncmp(continut, "exit", 4) == 0) return -1;
    
    else fprintf(stderr, "comanda inexistenta");
    return 0;
}