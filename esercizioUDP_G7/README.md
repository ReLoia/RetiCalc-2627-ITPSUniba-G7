# Esonero Reti di Calcolatori a.a. 2026-27

**II Assegnazione di Laboratorio: socket UDP e DNS**

Gruppo G7. Il sistema operativo utilizzato è **Arch Linux**. La scadenza per la consegna su GitHub è il 16 dicembre 2026.

## Progetti

| Progetto Eclipse CDT | Sorgente principale | File inclusi nel progetto |
|---|---|---|
| `clientUDP_G7/` | `client.c` | `udp.c`, `udp.h`, `Makefile`, `.project`, `.cproject` |
| `serverUDP_G7/` | `server.c` | `udp.c`, `udp.h`, `Makefile`, `.project`, `.cproject` |

Ogni cartella contiene una copia identica di `udp.c` e `udp.h`, con le funzioni portabili per le socket, la validazione della porta e i controlli sui caratteri. Si può copiare, importare e compilare ciascun progetto da solo.

## Protocollo UDP su IPv4

1. Il client legge da tastiera il nome host e la porta del server. Risolve il nome con `gethostbyname()` e invia una sola volta il saluto `#HELLO`.
2. Il server riconosce il saluto esatto, cerca il nome del mittente con `gethostbyaddr()`, stampa il saluto e il nome host e risponde con `OK`. Se il nome non è disponibile, stampa l'indirizzo IPv4. Il carattere `#` distingue il saluto dalle stringhe alfanumeriche, quindi `HELLO` è un dato valido.
3. Il client stampa `OK`. Per ogni riga di 1–255 lettere ASCII o cifre invia l'intera stringa in un datagramma, senza terminatore nullo né ritorno a capo.
4. Il server converte in maiuscolo le vocali `aeiou` e conserva tutti gli altri caratteri. Con una sola `sendto()` restituisce l'intera stringa all'IP e alla porta indicati da `recvfrom()`.
5. Il client accetta le risposte dall'IP e dalla porta del server. Stampa in ordine le vocali maiuscole presenti nella risposta, oppure `Nessuna` se mancano, e chiede la riga successiva.
6. Premendo **Invio su una riga vuota**, il client termina localmente senza inviare datagrammi. Il server continua a servire gli altri client sulla stessa socket, senza mantenere sessioni. Per arrestarlo, premi **Ctrl+C** nel suo terminale.

UDP non garantisce la consegna dei datagrammi. Se una richiesta o una risposta si perde, il client può restare in attesa. Il protocollo non prevede ritrasmissioni.

## Importazione e compilazione in Eclipse CDT

1. Apri Eclipse IDE for C/C++ Developers. Servono un compilatore C e GNU Make accessibili dal `PATH` di Eclipse. Su Windows usa MinGW-w64.
2. Scegli **File → Import… → General → Existing Projects into Workspace**. In **Select root directory** seleziona `esercizioUDP_G7`.
3. Seleziona **clientUDP_G7** e **serverUDP_G7**, poi **Finish**. Per importarne uno solo puoi selezionare la sua cartella come radice.
4. Ogni progetto usa il proprio `Makefile`. Se su Windows GNU Make si chiama `mingw32-make`, apri **Project → Properties → C/C++ Build → Builder Settings** per ciascun progetto, disattiva **Use default build command** e imposta `mingw32-make`. [Impostazioni del builder CDT](https://help.eclipse.org/latest/topic/org.eclipse.cdt.doc.user/reference/cdt_u_newproj_buildset.htm)
5. Seleziona **Project → Build All** per compilare entrambi, oppure **Build Project** per il solo progetto selezionato. Trovi l'eseguibile nella cartella del progetto.

## Compilazione ed esecuzione da terminale

Esegui i comandi partendo da `esercizioUDP_G7`. Negli esempi il server ascolta sulla porta UDP `5000`. Puoi scegliere una porta libera da 1 a 65535.

### Linux e macOS

Compila con il compilatore C di sistema.

```sh
cc -std=c11 -Wall -Wextra -Wpedantic serverUDP_G7/server.c serverUDP_G7/udp.c -o serverUDP_G7/server
cc -std=c11 -Wall -Wextra -Wpedantic clientUDP_G7/client.c clientUDP_G7/udp.c -o clientUDP_G7/client
```

Gli stessi programmi si compilano anche con `make -C serverUDP_G7` e `make -C clientUDP_G7`. Avvia il server in un terminale e il client in un altro.

```sh
./serverUDP_G7/server 5000
```

```sh
./clientUDP_G7/client
```

### Windows con MinGW-w64

In PowerShell, con il GCC di MinGW-w64 nel `PATH`, compila collegando la libreria Winsock.

```powershell
gcc -std=c11 -Wall -Wextra -Wpedantic serverUDP_G7/server.c serverUDP_G7/udp.c -o serverUDP_G7/server.exe -lws2_32
gcc -std=c11 -Wall -Wextra -Wpedantic clientUDP_G7/client.c clientUDP_G7/udp.c -o clientUDP_G7/client.exe -lws2_32
```

Puoi anche usare `mingw32-make -C serverUDP_G7` e `mingw32-make -C clientUDP_G7`. Avvia i programmi in due terminali.

```powershell
.\serverUDP_G7\server.exe 5000
```

```powershell
.\clientUDP_G7\client.exe
```

## Esempio di esecuzione

Sul client, l'ultimo Invio termina il programma.

```text
Nome host del server: localhost
Porta del server: 5000
OK
Inserisci una stringa alfanumerica (Invio per uscire): Ciao123
IAO
Inserisci una stringa alfanumerica (Invio per uscire): HELLO
EO
Inserisci una stringa alfanumerica (Invio per uscire): bcdfg
Nessuna
Inserisci una stringa alfanumerica (Invio per uscire):
```

Le tre risposte complete del server sono `CIAO123`, `HELLO` e `bcdfg`. Nel terminale del server, se il nome inverso del client è `localhost`, compare il solo saluto iniziale dopo la riga di avvio.

```text
Server in ascolto sulla porta 5000
#HELLO ricevuto dal client con nomehost: localhost
```
