#include "udp.h"

#include <ctype.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>

#ifndef _WIN32
#include <unistd.h>
#endif

int avvia_socket(void)
{
#ifdef _WIN32
    WSADATA dati;
    return WSAStartup(MAKEWORD(2, 2), &dati) == 0;
#else
    return 1;
#endif
}

void termina_socket(void)
{
#ifdef _WIN32
    WSACleanup();
#endif
}

void chiudi_socket(SOCKET socket)
{
#ifdef _WIN32
    closesocket(socket);
#else
    close(socket);
#endif
}

int ricezione_da_ripetere(void)
{
#ifdef _WIN32
    int errore = WSAGetLastError();
    /* Winsock segnala come errore anche un datagramma più grande del buffer. */
    return errore == WSAEINTR || errore == WSAEMSGSIZE || errore == WSAECONNRESET;
#else
    return errno == EINTR || errno == ECONNREFUSED;
#endif
}

int leggi_porta(const char *riga, unsigned short *porta)
{
    char *fine;
    errno = 0;
    long valore = strtol(riga, &fine, 10);

    if (fine == riga || errno == ERANGE || valore < 1 || valore > 65535)
        return 0;
    while (isspace((unsigned char)*fine))
        fine++;
    if (*fine != '\0')
        return 0;

    *porta = (unsigned short)valore;
    return 1;
}

int e_alfanumerica(const char *testo, int lunghezza)
{
    for (int i = 0; i < lunghezza; i++) {
        if (!isalnum((unsigned char)testo[i]))
            return 0;
    }
    return lunghezza > 0;
}

int e_vocale(char carattere)
{
    return carattere != '\0' && strchr("aeiouAEIOU", carattere) != NULL;
}
