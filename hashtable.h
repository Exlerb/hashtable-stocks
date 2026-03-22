#ifndef HASHTABLE_H
#define HASHTABLE_H

#include "types.h"

/* djb2-Hashfunktion – liefert einen Indexwert fuer den gegebenen String */
unsigned long hash_string(const char* str);

/* Quadratische Sondierung: (original + versuch^2) % TABLE_SIZE */
int quadratic_probe(int original, int attempt);

/* Setzt alle Eintraege auf ENTRY_EMPTY und den Zaehler auf 0 */
void hashtable_init(HashTable* table);

/* Fuegt eine Aktie unter dem gegebenen Schluessel ein.
   Gibt den verwendeten Slot-Index zurueck, oder -1 wenn die Tabelle voll ist. */
int hashtable_add(HashTable* table, char* key, Stock* stock);

/* Markiert den Slot als Tombstone (ENTRY_DELETED) und dekrementiert den Zaehler */
void hashtable_remove(HashTable* table, int index);

/* Sucht in beiden Tabellen nach dem Schluessel (Name oder Kuerzel).
   Gibt einen Zeiger auf die Aktie zurueck, oder NULL wenn nichts gefunden. */
Stock* find_stock(HashTable* nametable, HashTable* symboltable, const char* key);

#endif /* HASHTABLE_H */
