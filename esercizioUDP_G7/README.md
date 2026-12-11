# Esonero Reti di Calcolatori 2026–27 · Gruppo G7

Seconda assegnazione di laboratorio sulle socket UDP. Il client estrae le vocali da una stringa alfanumerica e il server le restituisce in maiuscolo. Il collaudo è stato eseguito su Arch Linux.

Il sorgente del client è in `client-UDP_G7/client.c`, quello del server in `serverUDP_G7/server.c`. Entrambi usano `comune/udp.h` e `comune/udp.c` per le operazioni comuni alle due piattaforme e la validazione di porte e vocali.

## Compilazione

Dalla cartella `esercizioUDP_G7`, su Linux o macOS, esegui

```sh
cc -std=c11 -Wall -Wextra -Wpedantic serverUDP_G7/server.c comune/udp.c -o server
cc -std=c11 -Wall -Wextra -Wpedantic client-UDP_G7/client.c comune/udp.c -o client
```

Su Windows, con GCC di MinGW-w64, esegui

```powershell
gcc -std=c11 -Wall -Wextra -Wpedantic serverUDP_G7/server.c comune/udp.c -o server.exe -lws2_32
gcc -std=c11 -Wall -Wextra -Wpedantic client-UDP_G7/client.c comune/udp.c -o client.exe -lws2_32
```

## Esecuzione

1. Avvia il server con `./server 5000` (su Windows `.\server.exe 5000`). Puoi scegliere un'altra porta UDP libera tra 1 e 65535.
2. In un secondo terminale, avvia `./client` (su Windows `.\client.exe`). Inserisci il nome host del server e la stessa porta. Per una prova sulla stessa macchina usa `localhost`.
3. Dopo `OK`, inserisci da 1 a 255 lettere o cifre. Il client mostra il numero di vocali e stampa in ordine le risposte ricevute. Se la stringa contiene solo consonanti o cifre, mostra il conteggio zero e termina.
4. Puoi avviare altri client sulla stessa porta. Il server rimane in ascolto fino a `Ctrl+C`.

Esempio sul terminale del client

```text
Nome host del server: localhost
Porta del server: 5000
OK
Inserisci una stringa alfanumerica: Ciao123
Vocali trovate: 3
IAO
```

Sul terminale del server, se l'indirizzo del client si risolve in `localhost`, compare

```text
Server in ascolto sulla porta 5000
HELLO ricevuto dal client con nomehost: localhost
```

## Protocollo

| Datagramma dal client | Risposta del server |
|---|---|
| `HELLO` (5 byte) | `OK` (2 byte) |
| Una vocale di `aeiouAEIOU` (1 byte) | La stessa vocale maiuscola (1 byte) |

Il client risolve il nome del server con `gethostbyname()`. Il server usa un'unica socket IPv4 e risponde all'indirizzo e alla porta indicati da `recvfrom()`. All'arrivo di `HELLO` cerca il nome del mittente con `gethostbyaddr()`. Se la ricerca fallisce, stampa l'indirizzo IPv4. Il server distingue i datagrammi per lunghezza e contenuto e ignora quelli fuori protocollo.

Ogni datagramma contiene solo i byte indicati in tabella, senza `\0` o ritorno a capo. Il conteggio resta sul client. Per ogni vocale il client esegue una `sendto()` e attende la risposta dall'IP e dalla porta del server prima di passare alla successiva. Dopo l'ultima risposta termina senza inviare altri datagrammi.

UDP non garantisce la consegna dei datagrammi. In assenza di timeout o ritrasmissioni, se si perde una richiesta o una risposta il client può rimanere in attesa indefinitamente.
