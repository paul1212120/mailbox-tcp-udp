#include "structuri.h"
#include "client.h"
#include "aux.h"

int main(int argc, char *argv[]) {
    unsigned int tcp_sock, udp_sock, nr_fd = 3, i;
    uint16_t port;    
    struct pollfd poll_fds[3];

    if(sscanf(argv[1], "%hu", &port) != 1) {
        fprintf(stderr, "port inexistent");
        return -1;
    }

    if(argc != 2) {
        fprintf(stderr, "prea multe/putine argumente");
        return -1;
    }

    if(pornire_server(port, &udp_sock, &tcp_sock) == -1) return -1;

    poll_fds[0].fd = STDIN_FILENO;
    poll_fds[0].events = POLLIN;

    poll_fds[1].fd = tcp_sock;
    poll_fds[1].events = POLLIN;

    poll_fds[2].fd = udp_sock;
    poll_fds[2].events = POLLIN;

    while(1) {       
        poll(poll_fds, nr_fd, -1);

        if(poll_fds[0].revents & POLLIN) {
            unsigned char comanda[6];

            if(fgets(comanda, 5, stdin) != NULL) {
                if(strncmp(comanda, "exit", 4) == 0) {
                    deconectare_clienti();
                    break;
                } else fprintf(stderr, "comanda inexistenta");
            }
        }

        if(poll_fds[1].revents & POLLIN) {
            nr_fd = verificare_clienti(tcp_sock, poll_fds, &nr_fd);
            continue;
        }

        if(poll_fds[2].revents & POLLIN) {
            trimitere_mesaj(udp_sock);
            continue;
        }

        for(i = 3; i < nr_fd; i++)
            if(poll_fds[i].revents & POLLIN) {
                nr_fd = verificare_mesaj(i, poll_fds, &nr_fd);
                break;
            }
    }  

    if(close(udp_sock) < 0) {
        fprintf(stderr, "eroare socket");
        return -1;
    }
    
    if(close(tcp_sock) < 0) {
        fprintf(stderr, "eroare socket");
        return -1;
    }
    
    return 0;
}