#include <iostream>
#include <sqlite3.h>
using namespace std;

int main() {

sqlite3 *db;
int risultato = sqlite3_open("spese.db", &db);
sqlite3_exec(db, "PRAGMA foreign_keys = ON;", NULL, NULL, NULL);

if (risultato != SQLITE_OK) {
    cout << "Errore nell'apertura del database" << endl;
}
else {
    cout << "Database collegato correttamente" << endl;
}

    cout << "SISTEMA DI GESTIONE DELLE SPESE PERSONALI DI BUDGET" << endl;

int scelta;
do {

    cout << "1. Gestione categorie" << endl;
    cout << "2. Inserimento spesa" << endl;
    cout << "3. Impostazione budget mensile" << endl;
    cout << "4. Visualizzazione report" << endl;
    cout << "5. Esci" << endl;

    cout << "Scegli un'opzione: ";
    cin >> scelta;

if (scelta == 1) {
    char categoria[100];

    cout << "Hai scelto Gestione categorie" << endl;
 
    cout << "Inserisci il nome della categoria: ";
    cin >> categoria;

    if (categoria[0] == '\0') {
        cout << "Errore: il nome della categoria non può essere vuoto" << endl;
        }
    else {  
    sqlite3_stmt *controllo;
sqlite3_prepare_v2(db, "SELECT id_categoria FROM CATEGORIE WHERE nome = ?;", -1, &controllo, NULL);
sqlite3_bind_text(controllo, 1, categoria, -1, SQLITE_TRANSIENT);

int verifica = sqlite3_step(controllo);
sqlite3_finalize(controllo);
if (verifica == SQLITE_ROW) {
    cout << "Errore: questa categoria esiste già" << endl;
}
else {
    sqlite3_stmt *stmt;
    int risultatoInserimento = sqlite3_prepare_v2(db, "INSERT INTO CATEGORIE (nome) VALUES (?);", -1, &stmt, NULL);
    sqlite3_bind_text(stmt, 1, categoria, -1, SQLITE_TRANSIENT);
    risultatoInserimento = sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    if (risultatoInserimento == SQLITE_DONE) {
    cout << "Categoria inserita correttamente" << endl;
}
    else {
    cout << "Errore: categoria non inserita" << endl;
    }
    }
    }
}
else if (scelta == 2) {
    cout << "Hai scelto Inserimento spesa" << endl;
    char data[11];

cout << "Inserisci la data (YYYY-MM-DD): ";
cin >> data;

float importo;

cout << "Inserisci l'importo della spesa: ";
cin >> importo;
if (importo <= 0) {
    cout << "Errore: l'importo deve essere maggiore di zero" << endl;
}
else {
    cout << "Importo valido" << endl;

char categoriaSpesa[100];

cout << "Inserisci la categoria della spesa: ";
cin >> categoriaSpesa;

sqlite3_stmt *controlloCategoria;
sqlite3_prepare_v2(db, "SELECT id_categoria FROM CATEGORIE WHERE nome = ?;", -1, &controlloCategoria, NULL);
sqlite3_bind_text(controlloCategoria, 1, categoriaSpesa, -1, SQLITE_TRANSIENT);

int verificaCategoria = sqlite3_step(controlloCategoria);
int idCategoria = sqlite3_column_int(controlloCategoria, 0);

sqlite3_finalize(controlloCategoria);

if (verificaCategoria == SQLITE_DONE) {
    cout << "Errore: la categoria non esiste" << endl;
}
else {
    cout << "Categoria trovata correttamente" << endl;

    char descrizione[100];

cout << "Inserisci una descrizione (oppure - se non vuoi inserirla): ";
cin >> descrizione;

sqlite3_stmt *inserimentoSpesa;

int risultatoSpesa = sqlite3_prepare_v2(db,
    "INSERT INTO SPESE (data, importo, id_categoria, descrizione) VALUES (?, ?, ?, ?);",
    -1, &inserimentoSpesa, NULL);

    sqlite3_bind_text(inserimentoSpesa, 1, data, -1, SQLITE_TRANSIENT);

    sqlite3_bind_double(inserimentoSpesa, 2, importo);

    sqlite3_bind_int(inserimentoSpesa, 3, idCategoria);

    sqlite3_bind_text(inserimentoSpesa, 4, descrizione, -1, SQLITE_TRANSIENT);

    risultatoSpesa = sqlite3_step(inserimentoSpesa);
sqlite3_finalize(inserimentoSpesa);

if (risultatoSpesa == SQLITE_DONE) {
    cout << "Spesa inserita correttamente" << endl;
}
else {
    cout << "Errore: spesa non inserita" << endl;
}
}
}
}

else if (scelta == 3) {
    cout << "Hai scelto Impostazione budget mensile" << endl;

    char mese[8];

    cout << "Inserisci il mese (YYYY-MM): ";
    cin >> mese;

    char categoriaBudget[100];

    cout << "Inserisci la categoria: ";
    cin >> categoriaBudget;

    float importoBudget;

    cout << "Inserisci l'importo del budget: ";
    cin >> importoBudget;

    if (importoBudget <= 0) {
        cout << "Errore: il budget deve essere maggiore di zero" << endl;
    }
    else {
        cout << "Importo del budget valido" << endl;

        sqlite3_stmt *controlloBudget;

        sqlite3_prepare_v2(db,
            "SELECT id_categoria FROM CATEGORIE WHERE nome = ?;",
            -1, &controlloBudget, NULL);

        sqlite3_bind_text(controlloBudget, 1, categoriaBudget, -1, SQLITE_TRANSIENT);

        int verificaBudget = sqlite3_step(controlloBudget);

        if (verificaBudget == SQLITE_DONE) {
            cout << "Errore: la categoria non esiste" << endl;
        }
        else if (verificaBudget == SQLITE_ROW) {
            int idCategoriaBudget = sqlite3_column_int(controlloBudget, 0);

            sqlite3_finalize(controlloBudget);

            cout << "Categoria trovata correttamente" << endl;

            sqlite3_stmt *controlloEsistente;

            sqlite3_prepare_v2(db,
                "SELECT id_budget FROM BUDGET WHERE mese = ? AND id_categoria = ?;",
                -1, &controlloEsistente, NULL);

            sqlite3_bind_text(controlloEsistente, 1, mese, -1, SQLITE_TRANSIENT);
            sqlite3_bind_int(controlloEsistente, 2, idCategoriaBudget);

            int verificaEsistente = sqlite3_step(controlloEsistente);

            sqlite3_finalize(controlloEsistente);

            if (verificaEsistente == SQLITE_ROW) {
                sqlite3_stmt *aggiornaBudget;

                sqlite3_prepare_v2(db,
                    "UPDATE BUDGET SET importo = ? WHERE mese = ? AND id_categoria = ?;",
                    -1, &aggiornaBudget, NULL);

                sqlite3_bind_double(aggiornaBudget, 1, importoBudget);
                sqlite3_bind_text(aggiornaBudget, 2, mese, -1, SQLITE_TRANSIENT);
                sqlite3_bind_int(aggiornaBudget, 3, idCategoriaBudget);

                int risultatoAggiornamento = sqlite3_step(aggiornaBudget);

                sqlite3_finalize(aggiornaBudget);

                if (risultatoAggiornamento == SQLITE_DONE) {
                    cout << "Budget aggiornato correttamente" << endl;
                }
                else {
                    cout << "Errore: impossibile aggiornare il budget" << endl;
                }
            }
            else {
                sqlite3_stmt *inserisciBudget;

                sqlite3_prepare_v2(db,
                    "INSERT INTO BUDGET (mese, id_categoria, importo) VALUES (?, ?, ?);",
                    -1, &inserisciBudget, NULL);

                sqlite3_bind_text(inserisciBudget, 1, mese, -1, SQLITE_TRANSIENT);
                sqlite3_bind_int(inserisciBudget, 2, idCategoriaBudget);
                sqlite3_bind_double(inserisciBudget, 3, importoBudget);

                int risultatoInserimentoBudget = sqlite3_step(inserisciBudget);

                sqlite3_finalize(inserisciBudget);

                if (risultatoInserimentoBudget == SQLITE_DONE) {
                    cout << "Budget inserito correttamente" << endl;
                }
                else {
                    cout << "Errore: impossibile inserire il budget" << endl;
                }
            }
        }
        else {
            cout << "Errore durante la ricerca della categoria" << endl;
            sqlite3_finalize(controlloBudget);
        }
    }
}

else if (scelta == 4) {
    cout << "Hai scelto Visualizzazione report" << endl;
int sceltaReport;

cout << "1. Totale spese per categoria" << endl;
cout << "2. Spese mensili rispetto al budget" << endl;
cout << "3. Elenco di tutte le spese" << endl;

cout << "Scegli un report: ";
cin >> sceltaReport;

if (sceltaReport == 1) {
    cout << "Hai scelto Totale spese per categoria" << endl;

    sqlite3_stmt *reportCategorie;

    sqlite3_prepare_v2(db,
        "SELECT id_categoria, SUM(importo) FROM SPESE GROUP BY id_categoria;",
        -1, &reportCategorie, NULL);

    while (sqlite3_step(reportCategorie) == SQLITE_ROW) {
    cout << "Categoria " << sqlite3_column_int(reportCategorie, 0)
         << ": " << sqlite3_column_double(reportCategorie, 1)
         << " euro" << endl;
}

sqlite3_finalize(reportCategorie);
}
else if (sceltaReport == 2) {
    cout << "Hai scelto Spese mensili rispetto al budget" << endl;

    char meseReport[8];

    cout << "Inserisci il mese (YYYY-MM): ";
    cin >> meseReport;

sqlite3_stmt *reportBudget;

sqlite3_prepare_v2(db,
    "SELECT id_categoria, importo FROM BUDGET WHERE mese = ?;",
    -1, &reportBudget, NULL);

sqlite3_bind_text(reportBudget, 1, meseReport, -1, SQLITE_TRANSIENT);
while (sqlite3_step(reportBudget) == SQLITE_ROW) {

    int idCategoria = sqlite3_column_int(reportBudget, 0);
    float budget = sqlite3_column_double(reportBudget, 1);

    sqlite3_stmt *reportSpese;

    sqlite3_prepare_v2(db,
        "SELECT SUM(importo) FROM SPESE WHERE id_categoria = ? AND substr(data, 1, 7) = ?;",
        -1, &reportSpese, NULL);

    sqlite3_bind_int(reportSpese, 1, idCategoria);
    sqlite3_bind_text(reportSpese, 2, meseReport, -1, SQLITE_TRANSIENT);

    sqlite3_step(reportSpese);

    float totaleSpese = sqlite3_column_double(reportSpese, 0);

    sqlite3_finalize(reportSpese);

    cout << "Categoria: " << idCategoria << endl;
    cout << "Budget: " << budget << " euro" << endl;
    cout << "Spese: " << totaleSpese << " euro" << endl;

    if (totaleSpese > budget) {
        cout << "Budget superato!" << endl;
    }
    else {
        cout << "Budget rispettato!" << endl;
    }
}

sqlite3_finalize(reportBudget);
}

else if (sceltaReport == 3) {
    cout << "Hai scelto Elenco di tutte le spese" << endl;

    sqlite3_stmt *elencoSpese;

    sqlite3_prepare_v2(db,
        "SELECT data, importo, id_categoria, descrizione FROM SPESE ORDER BY data;",
        -1, &elencoSpese, NULL);
    cout << "Query preparata" << endl;

    cout << "Ricerca delle spese in corso..." << endl;

    while (sqlite3_step(elencoSpese) == SQLITE_ROW) {
        cout << "Data: " << sqlite3_column_text(elencoSpese, 0) << endl;
        cout << "Importo: " << sqlite3_column_double(elencoSpese, 1) << " euro" << endl;
        cout << "Categoria: " << sqlite3_column_int(elencoSpese, 2) << endl;
        cout << "Descrizione: " << sqlite3_column_text(elencoSpese, 3) << endl;
        cout << "----------------------" << endl;
    }

    sqlite3_finalize(elencoSpese);
}
else {
    cout << "Scelta non valida" << endl;
}
}
else if (scelta == 5) {
    cout << "Hai scelto Esci" << endl;
}
else {
    cout << "Scelta non valida" << endl;
}
} while (scelta !=5);

sqlite3_close(db);
    return 0;
}