#include <string.h>
#include "hashtable.h"

unsigned long hash_string(const char* str) {
    unsigned long hash = 5381;
    int c;
    while ((c = *str++))
        hash = ((hash << 5) + hash) + c;
    return hash % TABLE_SIZE;
}

int quadratic_probe(int original, int attempt) {
    return (original + attempt * attempt) % TABLE_SIZE;
}

void hashtable_init(HashTable* table) {
    for (int i = 0; i < TABLE_SIZE; i++)
        table->entries[i].status = ENTRY_EMPTY;
    table->count = 0;
}

/*
 * Fügt eine Aktie in die Tabelle ein.
 * Wir merken uns den ersten Tombstone-Slot auf dem Weg, damit wir ihn
 * wiederverwenden können – das hält die Sondierungsketten kurz.
 * Gestoppt wird die Suche nur bei einem wirklich leeren Slot (ENTRY_EMPTY).
 * Rückgabe: der verwendete Slot-Index, oder -1 wenn gar kein Platz mehr ist.
 */
int hashtable_add(HashTable* table, char* key, Stock* stock) {
    
    if (!table || !key || !stock) return -1;

    int original      = hash_string(key);
    int index         = original;
    int first_deleted = -1;

    for (int attempt = 1; ; attempt++) {
        if (table->entries[index].status == ENTRY_EMPTY) {
            /* Falls wir vorher einen Tombstone gesehen haben, den lieber nehmen */
            int insert_at = (first_deleted != -1) ? first_deleted : index;
            table->entries[insert_at].stock  = stock;
            table->entries[insert_at].status = ENTRY_OCCUPIED;
            table->count++;
            return insert_at;
        }
        if (table->entries[index].status == ENTRY_DELETED && first_deleted == -1)
            first_deleted = index;

        if (attempt > TABLE_SIZE) {
            /* Tabelle komplett voll – letzter Ausweg: Tombstone-Slot benutzen */
            if (first_deleted != -1) {
                table->entries[first_deleted].stock  = stock;
                table->entries[first_deleted].status = ENTRY_OCCUPIED;
                table->count++;
                return first_deleted;
            }
            return -1;
        }
        index = quadratic_probe(original, attempt);
    }
}

/*
 * Löschen mit Tombstone-Strategie.
 * Wir setzen den Status auf ENTRY_DELETED statt ENTRY_EMPTY, weil sonst
 * die Sondierungskette unterbrochen wird und spätere Suchen fehlschlagen
 * könnten – Einträge die über diesen Slot hinaus eingefügt wurden,
 * wären dann nicht mehr auffindbar.
 */
void hashtable_remove(HashTable* table, int index) {
    table->entries[index].status = ENTRY_DELETED;  /* Tombstone setzen */
    table->entries[index].stock  = NULL;
    table->count--;
}

/*
 * Sucht nach einer Aktie anhand eines Schlüssels (Name oder Kürzel).
 * Beide Tabellen werden unabhängig voneinander durchsucht – erst die
 * Namenstabelle, dann die Symboltabelle. Tombstones werden übersprungen,
 * nur ein echter leerer Slot beendet die Suche.
 */
Stock* find_stock(HashTable* nametable, HashTable* symboltable, const char* key) {
    int original = hash_string(key);
    int index;

    /* Zuerst in der Namenstabelle suchen */
    index = original;
    for (int attempt = 1; nametable->entries[index].status != ENTRY_EMPTY; attempt++) {
        if (nametable->entries[index].status == ENTRY_OCCUPIED &&
            strcmp(nametable->entries[index].stock->name, key) == 0)
            return nametable->entries[index].stock;
        if (attempt > TABLE_SIZE) break;
        index = quadratic_probe(original, attempt);
    }

    /* Nichts gefunden – in der Symboltabelle weitersuchen */
    index = original;
    for (int attempt = 1; symboltable->entries[index].status != ENTRY_EMPTY; attempt++) {
        if (symboltable->entries[index].status == ENTRY_OCCUPIED &&
            strcmp(symboltable->entries[index].stock->symbol, key) == 0)
            return symboltable->entries[index].stock;
        if (attempt > TABLE_SIZE) break;
        index = quadratic_probe(original, attempt);
    }

    return NULL;
}
