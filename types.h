#ifndef TYPES_H
#define TYPES_H

#define TABLE_SIZE 1000
#define WKN_LEN    7
#define NAME_LEN   100
#define SYMBOL_LEN 7
#define DATE_LEN   11

/* Mögliche Zustände eines Hash-Eintrags */
#define ENTRY_EMPTY    0   /* noch nie belegt – Sondierung endet hier     */
#define ENTRY_OCCUPIED 1   /* Eintrag aktiv                               */
#define ENTRY_DELETED  2   /* Tombstone: gelöscht, Sondierung weitermachen! */

/* Kursdaten fuer einen einzelnen Handelstag */
typedef struct {
    char  date[DATE_LEN];
    float close;
    int   volume;
    float open;
    float high;
    float low;
} DailyData;

/* Eine Aktie mit den letzten 30 Kurswerten */
typedef struct {
    char      wkn[WKN_LEN];
    char      name[NAME_LEN];
    char      symbol[SYMBOL_LEN];
    int       name_index;    /* Position in der Namenstabelle   */
    int       symbol_index;  /* Position in der Symboltabelle   */
    DailyData history[30];
    int       history_count;
} Stock;

/* Ein einzelner Slot in der Hashtabelle */
typedef struct {
    Stock* stock;
    int    status;
} HashEntry;

/* Die eigentliche Hashtabelle */
typedef struct {
    HashEntry entries[TABLE_SIZE];
    int       count;
} HashTable;

/* Alle unterstuetzten Befehle */
typedef enum {
    CMD_ADD,
    CMD_DEL,
    CMD_IMPORT,
    CMD_SEARCH,
    CMD_PLOT,
    CMD_SAVE,
    CMD_LOAD,
    CMD_QUIT,
    CMD_UNKNOWN
} Command;

#endif /* TYPES_H */
