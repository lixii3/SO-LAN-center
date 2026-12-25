# LAN Center Booking System

Semplice sistema client-server per prenotare le postazioni di un LAN center.

## Avvio

Dalla cartella principale del progetto, compila client e server:

```sh
make
```

Avvia il server in un terminale:

```sh
./server
```

In un secondo terminale avvia il client:

```sh
./client
```

Oppure puoi eseguire separatamente
```sh
make run-server
```
```sh
make run-client
```

Per impostazione predefinita il server usa `127.0.0.1:12345`. Per collegarti
a un server su un altro indirizzo, avvialo così:

```sh
./client <indirizzo-server>
```

Il server accetta anche indirizzo e porta opzionali:

```sh
./server [indirizzo] [porta]
```

Avvia sempre il server dalla cartella principale del progetto: gli archivi
sono letti dalla cartella `data/`.

## Utilizzo

Nel menu usa le frecce e premi Invio per scegliere un'operazione. Accedi con
username e password; gli account dimostrativi sono in `data/users_db.csv`.

Gli utenti possono consultare le postazioni, inviare prenotazioni e vedere le
proprie richieste. L'amministratore può inoltre consultare e gestire tutte le
prenotazioni. Le prenotazioni e gli account sono conservati nei file CSV
della cartella `data/`.

Per chiudere il client, scegli **QUIT** oppure premi Ctrl-C. Per ulteriori
dettagli sui comandi, consulta [PROTOCOL.md](PROTOCOL.md).

