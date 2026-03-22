#ifndef STOCK_H
#define STOCK_H

#include "types.h"

/* Legt eine neue Aktie an und traegt sie in beide Tabellen ein */
void handle_add(HashTable* nametable, HashTable* symboltable,
                char* symbol, char* name, char* wkn);

/* Entfernt eine Aktie aus beiden Tabellen und gibt den Speicher frei */
void handle_del(HashTable* nametable, HashTable* symboltable, char* key);

/* Liest die Kursdaten aus data/<symbol>.csv und speichert die 30 aktuellsten */
int handle_import(HashTable* nametable, HashTable* symboltable, char* symbol);

/* Gibt den aktuellsten Kurseintrag einer Aktie aus */
void handle_search(HashTable* nametable, HashTable* symboltable, char* key);

/* Zeigt die Schlusskurse der letzten 30 Tage als ASCII-Grafik */
void handle_plot(HashTable* nametable, HashTable* symboltable, char* symbol);

#endif /* STOCK_H */
