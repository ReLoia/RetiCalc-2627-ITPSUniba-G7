#ifndef UDP_H
#define UDP_H

#define SALUTO_INIZIALE "#HELLO"
#define LUNGHEZZA_MASSIMA 255

#ifdef _WIN32
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0600
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
typedef int lunghezza_indirizzo;
#else
#include <arpa/inet.h>
#include <netdb.h>
#include <netinet/in.h>
#include <sys/socket.h>
typedef int SOCKET;
#define INVALID_SOCKET (-1)
typedef socklen_t lunghezza_indirizzo;
#endif

int avvia_socket(void);
void termina_socket(void);
void chiudi_socket(SOCKET socket);
int ricezione_da_ripetere(void);
int leggi_porta(const char *riga, unsigned short *porta);
int e_alfanumerica(const char *testo, int lunghezza);
int e_vocale(char carattere);

#endif
