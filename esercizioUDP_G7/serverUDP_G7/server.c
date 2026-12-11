#include "../comune/udp.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void gestisci_datagrammi(SOCKET server)
{
    /* Un byte in più permette di riconoscere anche i datagrammi troncati su POSIX. */
    char messaggio[LUNGHEZZA_MASSIMA + 1];

    for (;;) {
        struct sockaddr_in mittente;
        lunghezza_indirizzo dimensione = sizeof mittente;
        int n = (int)recvfrom(server, messaggio, sizeof messaggio, 0,
                              (struct sockaddr *)&mittente, &dimensione);
        if (n < 0) {
            if (ricezione_da_ripetere())
                continue;
            fprintf(stderr, "Errore durante la ricezione del datagramma.\n");
            return;
        }

        if (n == sizeof SALUTO_INIZIALE - 1 && memcmp(messaggio, SALUTO_INIZIALE, n) == 0) {
            struct hostent *host = gethostbyaddr((const char *)&mittente.sin_addr,
                                                sizeof mittente.sin_addr, AF_INET);
            char ip[INET_ADDRSTRLEN];
            const char *nome = host ? host->h_name :
                               inet_ntop(AF_INET, &mittente.sin_addr, ip, sizeof ip);
            printf("%.*s ricevuto dal client con nomehost: %s\n", n, messaggio,
                   nome ? nome : "sconosciuto");
            fflush(stdout);
            memcpy(messaggio, "OK", 2);
            n = 2;
        } else {
            if (n > LUNGHEZZA_MASSIMA || !e_alfanumerica(messaggio, n))
                continue;
            for (int i = 0; i < n; i++) {
                if (e_vocale(messaggio[i]))
                    messaggio[i] = (char)toupper((unsigned char)messaggio[i]);
            }
        }

        if (sendto(server, messaggio, n, 0, (struct sockaddr *)&mittente, dimensione) != n)
            fprintf(stderr, "Impossibile inviare la risposta al client.\n");
    }
}

int main(int argc, char *argv[])
{
    unsigned short porta;
    if (argc != 2 || !leggi_porta(argv[1], &porta)) {
        fprintf(stderr, "Uso: %s <porta da 1 a 65535>\n", argv[0]);
        return EXIT_FAILURE;
    }

    if (!avvia_socket()) {
        fprintf(stderr, "Impossibile inizializzare le socket.\n");
        return EXIT_FAILURE;
    }

    SOCKET server = socket(PF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (server == INVALID_SOCKET) {
        fprintf(stderr, "Impossibile creare la socket del server.\n");
        termina_socket();
        return EXIT_FAILURE;
    }

    struct sockaddr_in indirizzo = {0};
    indirizzo.sin_family = AF_INET;
    indirizzo.sin_port = htons(porta);
    indirizzo.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(server, (struct sockaddr *)&indirizzo, sizeof indirizzo) != 0) {
        fprintf(stderr, "Impossibile usare la porta %u.\n", (unsigned int)porta);
        chiudi_socket(server);
        termina_socket();
        return EXIT_FAILURE;
    }

    printf("Server in ascolto sulla porta %u\n", (unsigned int)porta);
    fflush(stdout);
    gestisci_datagrammi(server);

    chiudi_socket(server);
    termina_socket();
    return EXIT_FAILURE;
}
