#include "../comune/udp.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int leggi_input(const char *invito, char *riga, int capacita)
{
    for (;;) {
        fputs(invito, stdout);
        fflush(stdout);
        memset(riga, ' ', capacita);
        if (fgets(riga, capacita, stdin) == NULL)
            return 0;

        int cr_fuori_buffer = 0;
        if (memchr(riga, '\n', capacita) == NULL) {
            int carattere = getchar();
            if (carattere == '\r') {
                cr_fuori_buffer = 1;
                carattere = getchar();
            }
            if (carattere != '\n' && carattere != EOF) {
                do {
                    carattere = getchar();
                } while (carattere != '\n' && carattere != EOF);
                puts("Riga troppo lunga, riprova.");
                continue;
            }
        }

        size_t fine = strlen(riga);
        /* Un secondo terminatore indica che l'input conteneva già un byte nullo. */
        if (memchr(riga + fine + 1, '\0', capacita - fine - 1) != NULL) {
            puts("Carattere nullo nella riga, riprova.");
            continue;
        }
        if (fine > 0 && riga[fine - 1] == '\n')
            fine--;
        if (!cr_fuori_buffer && fine > 0 && riga[fine - 1] == '\r')
            fine--;
        riga[fine] = '\0';
        return 1;
    }
}

static int leggi_indirizzo(struct sockaddr_in *indirizzo)
{
    char riga[256];
    indirizzo->sin_family = AF_INET;

    for (;;) {
        if (!leggi_input("Nome host del server: ", riga, sizeof riga))
            return 0;
        struct hostent *host = riga[0] ? gethostbyname(riga) : NULL;
        if (host && host->h_addrtype == AF_INET &&
            host->h_length == sizeof indirizzo->sin_addr && host->h_addr_list[0]) {
            memcpy(&indirizzo->sin_addr, host->h_addr_list[0], sizeof indirizzo->sin_addr);
            break;
        }
        puts("Nome host non risolto in un indirizzo IPv4, riprova.");
    }

    for (;;) {
        unsigned short porta;
        if (!leggi_input("Porta del server: ", riga, sizeof riga))
            return 0;
        if (leggi_porta(riga, &porta)) {
            indirizzo->sin_port = htons(porta);
            return 1;
        }
        puts("Inserisci una porta da 1 a 65535.");
    }
}

static int ricevi_risposta(SOCKET server, const struct sockaddr_in *indirizzo,
                          char *risposta, int capacita)
{
    for (;;) {
        struct sockaddr_in mittente;
        lunghezza_indirizzo dimensione = sizeof mittente;
        int n = (int)recvfrom(server, risposta, capacita, 0,
                              (struct sockaddr *)&mittente, &dimensione);
        if (n < 0) {
            if (ricezione_da_ripetere())
                continue;
            return -1;
        }
        if (mittente.sin_addr.s_addr == indirizzo->sin_addr.s_addr &&
            mittente.sin_port == indirizzo->sin_port)
            return n;
    }
}

static int scambia_messaggi(SOCKET server, const struct sockaddr_in *indirizzo)
{
    char riga[LUNGHEZZA_MASSIMA + 1], risposta[LUNGHEZZA_MASSIMA + 1];
    const struct sockaddr *destinazione = (const struct sockaddr *)indirizzo;
    const int lunghezza_saluto = sizeof SALUTO_INIZIALE - 1;
    if (sendto(server, SALUTO_INIZIALE, lunghezza_saluto, 0,
               destinazione, sizeof *indirizzo) != lunghezza_saluto ||
        ricevi_risposta(server, indirizzo, risposta, sizeof risposta) != 2 ||
        memcmp(risposta, "OK", 2) != 0) {
        fprintf(stderr, "Scambio iniziale con il server fallito.\n");
        return EXIT_FAILURE;
    }
    printf("%.2s\n", risposta);

    while (leggi_input("Inserisci una stringa alfanumerica (Invio per uscire): ",
                       riga, sizeof riga)) {
        int lunghezza = (int)strlen(riga);
        if (lunghezza == 0)
            break;
        if (!e_alfanumerica(riga, lunghezza)) {
            puts("Inserisci solo lettere e cifre.");
            continue;
        }
        if (sendto(server, riga, lunghezza, 0, destinazione, sizeof *indirizzo) != lunghezza) {
            fprintf(stderr, "Impossibile inviare la stringa al server.\n");
            return EXIT_FAILURE;
        }
        if (ricevi_risposta(server, indirizzo, risposta, sizeof risposta) != lunghezza ||
            !e_alfanumerica(risposta, lunghezza)) {
            fprintf(stderr, "Risposta alla stringa mancante o non valida.\n");
            return EXIT_FAILURE;
        }

        int trovata = 0;
        for (int i = 0; i < lunghezza; i++) {
            if (e_vocale(risposta[i]) && isupper((unsigned char)risposta[i])) {
                putchar(risposta[i]);
                trovata = 1;
            }
        }
        if (!trovata)
            fputs("Nessuna", stdout);
        putchar('\n');
    }
    if (ferror(stdin)) {
        fprintf(stderr, "Errore durante la lettura da tastiera.\n");
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}

int main(void)
{
    if (!avvia_socket()) {
        fprintf(stderr, "Impossibile inizializzare le socket.\n");
        return EXIT_FAILURE;
    }

    struct sockaddr_in indirizzo = {0};
    if (!leggi_indirizzo(&indirizzo)) {
        termina_socket();
        return EXIT_FAILURE;
    }

    SOCKET server = socket(PF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (server == INVALID_SOCKET) {
        fprintf(stderr, "Impossibile creare la socket del client.\n");
        termina_socket();
        return EXIT_FAILURE;
    }

    int esito = scambia_messaggi(server, &indirizzo);
    chiudi_socket(server);
    termina_socket();
    return esito;
}
