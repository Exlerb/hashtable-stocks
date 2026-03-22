#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "stock.h"
#include "hashtable.h"

#define MAX_CSV_ROWS 500

/* ------------------------------------------------------------------ */
/*  interne Hilfsfunktionen – nicht nach außen sichtbar (static)       */
/* ------------------------------------------------------------------ */

/* snprintf statt sprintf – verhindert Buffer-Overflow wenn symbol zu lang */
static FILE* csv_open(const char* symbol, char* path_out, int path_size) {
    snprintf(path_out, path_size, "data/%s.csv", symbol);
    return fopen(path_out, "r");
}

static int csv_read_rows(FILE* file, DailyData* buf, int max_rows) {
    char line[200];
    int  count = 0;

    fgets(line, sizeof(line), file); /* Kopfzeile überspringen */

    while (fgets(line, sizeof(line), file) && count < max_rows) {
        DailyData* d = &buf[count];
        /* == 6 prüft ob alle Felder geparst wurden – kaputte Zeilen ignorieren */
        if (sscanf(line, "%[^,],$%f,%d,$%f,$%f,$%f",
                   d->date, &d->close, &d->volume,
                   &d->open, &d->high, &d->low) == 6)
            count++;
    }
    return count;
}

static void stock_price_range(const Stock* stock, float* min, float* max) {
    *min = 999999.0f;
    *max = 0.0f;
    for (int i = 0; i < stock->history_count; i++) {
        float c = stock->history[i].close;
        if (c < *min) *min = c;
        if (c > *max) *max = c;
    }
}

static int compare_dates_desc(const void* a, const void* b) {
    /* YYYY-MM-DD lässt sich direkt als String vergleichen */
    return strcmp(((DailyData*)b)->date, ((DailyData*)a)->date);
}

/* ------------------------------------------------------------------ */
/*  öffentliche Funktionen                                             */
/* ------------------------------------------------------------------ */

void handle_add(HashTable* nametable, HashTable* symboltable,
                char* symbol, char* name, char* wkn) {
    Stock* stock = malloc(sizeof(Stock));
    strcpy(stock->wkn,    wkn);
    strcpy(stock->name,   name);
    strcpy(stock->symbol, symbol);
    stock->history_count = 0;
    stock->name_index   = hashtable_add(nametable,   stock->name,   stock);
    stock->symbol_index = hashtable_add(symboltable, stock->symbol, stock);
    printf("Aktie %s hinzugefuegt\n", name);
}

void handle_del(HashTable* nametable, HashTable* symboltable, char* key) {
    Stock* stock = find_stock(nametable, symboltable, key);
    if (!stock) { printf("Nicht gefunden\n"); return; }
    hashtable_remove(nametable,   stock->name_index);
    hashtable_remove(symboltable, stock->symbol_index);
    free(stock);
    printf("Geloescht\n");
}

int handle_import(HashTable* nametable, HashTable* symboltable, char* symbol) {
    Stock* stock = find_stock(nametable, symboltable, symbol);
    if (!stock) { printf("Aktie %s nicht gefunden\n", symbol); return -1; }

    char  path[200];
    FILE* file = csv_open(symbol, path, sizeof(path));
    if (!file) { printf("Datei %s nicht gefunden\n", path); return -1; }

    DailyData temp[MAX_CSV_ROWS];
    int total = csv_read_rows(file, temp, MAX_CSV_ROWS);
    fclose(file);

    if (total == 0) { printf("Keine Kursdaten in %s\n", path); return 0; }

    qsort(temp, total, sizeof(DailyData), compare_dates_desc);

    int to_store = total < 30 ? total : 30;
    for (int i = 0; i < to_store; i++)
        stock->history[i] = temp[i];
    stock->history_count = to_store;

    printf("%d Kurse fuer %s importiert (aktuellster: %s)\n",
           to_store, symbol, stock->history[0].date);
    return to_store;
}

void handle_search(HashTable* nametable, HashTable* symboltable, char* key) {
    Stock* stock = find_stock(nametable, symboltable, key);
    if (!stock) { printf("Aktie '%s' nicht gefunden\n", key); return; }
    if (stock->history_count == 0) {
        printf("Keine Kursdaten fuer %s vorhanden\n", stock->symbol);
        return;
    }
    DailyData* d = &stock->history[0];
    printf("\n=== %s (%s) ===\n", stock->name, stock->symbol);
    printf("Datum:  %s\n",    d->date);
    printf("Close:  $%.2f\n", d->close);
    printf("Volume: %d\n",    d->volume);
    printf("Open:   $%.2f\n", d->open);
    printf("High:   $%.2f\n", d->high);
    printf("Low:    $%.2f\n", d->low);
}

void handle_plot(HashTable* nametable, HashTable* symboltable, char* symbol) {
    Stock* stock = find_stock(nametable, symboltable, symbol);
    if (!stock) { printf("Aktie '%s' nicht gefunden\n", symbol); return; }
    if (stock->history_count == 0) {
        printf("Keine Kursdaten fuer %s vorhanden\n", symbol);
        return;
    }

    float min, max;
    stock_price_range(stock, &min, &max);

    printf("\n=== %s (%s) - Schlusskurse ===\n", stock->name, stock->symbol);
    printf("Range: $%.2f - $%.2f\n\n", min, max);

    for (int row = 0; row < 20; row++) {
        float level = max - (row * (max - min) / 20.0f);
        printf("$%7.2f |", level);
        for (int day = 0; day < stock->history_count; day++)
            printf(stock->history[day].close >= level ? "**" : "  ");
        printf("\n");
    }

    printf("         ");
    for (int day = 0; day < stock->history_count; day++) printf("--");
    printf("\n         ");
    for (int day = 0; day < stock->history_count; day += 5)
        printf("%s  ", stock->history[day].date);
    printf("\n");
}
