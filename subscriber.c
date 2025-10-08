#include "structuri.h"
#include "aux_subs.h"

int main(int argc, char *argv[]) {
    unsigned int sock, reusit;
    unsigned char id[ID], ip[IP];
    uint16_t port;
    struct pollfd poll_fds[2];

    if(citire_tastatura(argc, argv, id, ip, &port) == -1) return -1;
 
    if(setvbuf(stdout, NULL, _IONBF, BUFSIZ) == -1) {
        fprintf(stderr, "dezactivare buffering nereusita");
        return -1;
    }

    sock = pornire_conexiune(ip, port, id);
    if(sock == -1)return -1;

    poll_fds[0].fd = STDIN_FILENO;
    poll_fds[0].events = POLLIN;

    poll_fds[1].fd = sock;
    poll_fds[1].events = POLLIN;

    while(1) {
        poll(poll_fds, 2, -1);

        if((poll_fds[1].revents & POLLIN) != 0) {
            if(procesare_mesaj(sock) == -1) break;
        }
        else if((poll_fds[0].revents & POLLIN) != 0) {
            reusit = citire_comanda(sock);
            if(reusit != 0) break;
        }
    }

    if(close(sock) < 0) {
        fprintf(stderr, "eroare socket");
        return -1;
    }
    
    return 0;
}