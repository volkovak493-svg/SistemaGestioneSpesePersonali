# Sistema di Gestione delle Spese Personali e del Budget

## Presentazione del progetto

Questo progetto è stato realizzato per gestire le spese personali e controllare il budget mensile.

Il programma è stato sviluppato in C++ e utilizza SQLite per salvare i dati.

## Funzionalità

Il programma permette di:
- Inserire e gestire le categorie.
- Registrare le spese indicando data, importo, categoria e descrizione.
- Impostare e modificare il budget mensile.
- Visualizzare il totale delle spese per categoria.
- Confrontare le spese con il budget.
- Visualizzare tutte le spese inserite.

## Database

Il database contiene tre tabelle:
- CATEGORIE
- SPESE
- BUDGET

Le tabelle sono collegate tramite chiavi esterne e contengono i principali vincoli per mantenere corretti i dati.

## Tecnologie utilizzate

- C++
- SQLite
- Visual Studio Code

## Come compilare il programma

Dopo aver aperto il terminale nella cartella del progetto, eseguire:

```bash
clang++ -std=c++17 main.cpp -o programma -I/opt/homebrew/opt/sqlite/include -L/opt/homebrew/opt/sqlite/lib -lsqlite3
```

## Come avviare il programma

Eseguire il comando:

```bash
./programma
```

Per creare il database da zero, utilizzare:

```bash
sqlite3 spese.db < database.sql
```
