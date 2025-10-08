CFLAGS = -Wall -Wextra -Wno-pointer-sign -Wno-unused-parameter -Wno-incompatible-pointer-types -Wno-sign-compare -lm
CC = gcc

all: server subscriber

server: server.o aux.o client.o
	$(CC) $(CFLAGS) -o server server.o aux.o client.o

server.o: server.c aux.h client.h structuri.h
	$(CC) $(CFLAGS) -c server.c

subscriber: subscriber.o aux_subs.o
	$(CC) $(CFLAGS) -o subscriber subscriber.o aux_subs.o

subscriber.o: subscriber.c aux_subs.h structuri.h
	$(CC) $(CFLAGS) -c subscriber.c

client.o: client.c client.h structuri.h
	$(CC) $(CFLAGS) -c client.c

aux.o: aux.c aux.h client.h structuri.h
	$(CC) $(CFLAGS) -c aux.c

aux_subs.o: aux_subs.c aux_subs.h structuri.h
	$(CC) $(CFLAGS) -c aux_subs.c

clean:
	rm -f server subscriber *.o