#ifndef PERSISTENCE_H
#define PERSISTENCE_H

#include <stdio.h>
#include "types.h"

/* Schreibt einen längen-präfixierten String in eine Binärdatei */
void write_string(FILE* f, const char* str);

/* Liest einen längen-präfixierten String aus einer Binärdatei */
void read_string(FILE* f, char* buf);

/* Speichert alle Aktien in eine Datei (Serialisierung). Gibt 0 zurück bei Erfolg, -1 bei Fehler. */
int handle_save(HashTable* nametable, HashTable* symboltable, char* filename);

/* Lädt alle Aktien aus einer Datei (Deserialisierung). Gibt die Anzahl der Aktien zurück, -1 bei Fehler. */
int handle_load(HashTable* nametable, HashTable* symboltable, char* filename);

#endif /* PERSISTENCE_H */
