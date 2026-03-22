#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "persistence.h"
#include "hashtable.h"

void write_string(FILE* f, const char* str) {
    int len = (int)strlen(str) + 1;
    fwrite(&len, sizeof(int), 1, f);
    fwrite(str,  1,           len, f);
}

void read_string(FILE* f, char* buf) {
    int len;
    fread(&len, sizeof(int), 1,   f);
    fread(buf,  1,           len, f);
}

int handle_save(HashTable* nametable, HashTable* symboltable, char* filename) {
    (void)symboltable; /* Symboltabelle wird beim Laden neu aufgebaut */
    FILE* file = fopen(filename, "wb");
    if (!file) { printf("Fehler beim Oeffnen von %s\n", filename); return -1; }

    fwrite(&nametable->count, sizeof(int), 1, file);

    for (int i = 0; i < TABLE_SIZE; i++) {
        if (nametable->entries[i].status != ENTRY_OCCUPIED) continue;
        Stock* s = nametable->entries[i].stock;
        write_string(file, s->wkn);
        write_string(file, s->name);
        write_string(file, s->symbol);
        fwrite(&s->name_index,    sizeof(int), 1, file);
        fwrite(&s->symbol_index,  sizeof(int), 1, file);
        fwrite(&s->history_count, sizeof(int), 1, file);
        for (int j = 0; j < s->history_count; j++)
            fwrite(&s->history[j], sizeof(DailyData), 1, file);
    }

    fclose(file);
    printf("Daten gespeichert in %s\n", filename);
    return 0;
}

int handle_load(HashTable* nametable, HashTable* symboltable, char* filename) {
    FILE* file = fopen(filename, "rb");
    if (!file) { printf("Fehler beim Oeffnen von %s\n", filename); return -1; }

    /* Vorhandene Aktien zuerst aus dem Speicher räumen */
    for (int i = 0; i < TABLE_SIZE; i++)
        if (nametable->entries[i].status == ENTRY_OCCUPIED)
            free(nametable->entries[i].stock);
    hashtable_init(nametable);
    hashtable_init(symboltable);

    int stock_count;
    fread(&stock_count, sizeof(int), 1, file);

    for (int i = 0; i < stock_count; i++) {
        Stock* s = malloc(sizeof(Stock));
        read_string(file, s->wkn);
        read_string(file, s->name);
        read_string(file, s->symbol);
        fread(&s->name_index,    sizeof(int), 1, file);
        fread(&s->symbol_index,  sizeof(int), 1, file);
        fread(&s->history_count, sizeof(int), 1, file);
        for (int j = 0; j < s->history_count; j++)
            fread(&s->history[j], sizeof(DailyData), 1, file);

        nametable->entries[s->name_index].stock    = s;
        nametable->entries[s->name_index].status   = ENTRY_OCCUPIED;
        nametable->count++;
        symboltable->entries[s->symbol_index].stock  = s;
        symboltable->entries[s->symbol_index].status = ENTRY_OCCUPIED;
        symboltable->count++;
    }

    fclose(file);
    printf("%d Aktien geladen aus %s\n", stock_count, filename);
    return stock_count;
}
