#include <stdio.h>
#include <sys/stat.h>
#include <sys/types.h>

#include "types.h"
#include "hashtable.h"
#include "stock.h"
#include "persistence.h"
#include "ui.h"

#define DATA_DIR "data"

/* Prüft ob der data/-Ordner existiert und legt ihn bei Bedarf an.
   Gibt 0 zurück wenn alles ok, -1 wenn was schiefgelaufen ist. */
static int ensure_data_dir(void) {
    struct stat st;
    if (stat(DATA_DIR, &st) == 0) {
        if (S_ISDIR(st.st_mode)) return 0; /* Ordner ist da, alles gut */
        printf("Fehler: '%s' existiert, ist aber kein Ordner.\n", DATA_DIR);
        return -1;
    }
    /* Ordner existiert noch nicht – anlegen */
    printf("Hinweis: '%s/' Ordner nicht gefunden. Wird erstellt...\n", DATA_DIR);
#ifdef _WIN32
    if (mkdir(DATA_DIR) != 0) {
#else
    if (mkdir(DATA_DIR, 0755) != 0) {
#endif
        printf("Fehler: '%s/' Ordner konnte nicht erstellt werden.\n", DATA_DIR);
        return -1;
    }
    printf("'%s/' Ordner erstellt. Bitte CSV-Dateien dort ablegen.\n", DATA_DIR);
    return 0;
}

int main(void) {
    if (ensure_data_dir() != 0) return 1;

    HashTable name_table, symbol_table;
    hashtable_init(&name_table);
    hashtable_init(&symbol_table);

    char input[200];
    while (1) {
        show_menu();
        if (!fgets(input, sizeof(input), stdin)) break;

        char cmd[10], arg1[100], arg2[100], arg3[100];
        int  args = sscanf(input, "%9s %99s %99s %99s", cmd, arg1, arg2, arg3);

        switch (get_command(cmd)) {
            case CMD_ADD:
                if (args >= 4) handle_add(&name_table, &symbol_table, arg1, arg2, arg3);
                else           printf("Usage: ADD <symbol> <name> <wkn>\n");
                break;
            case CMD_DEL:
                if (args >= 2) handle_del(&name_table, &symbol_table, arg1);
                else           printf("Usage: DEL <name|symbol>\n");
                break;
            case CMD_IMPORT:
                if (args >= 2) handle_import(&name_table, &symbol_table, arg1);
                else           printf("Usage: IMPORT <symbol>\n");
                break;
            case CMD_SEARCH:
                if (args >= 2) handle_search(&name_table, &symbol_table, arg1);
                else           printf("Usage: SEARCH <name|symbol>\n");
                break;
            case CMD_PLOT:
                if (args >= 2) handle_plot(&name_table, &symbol_table, arg1);
                else           printf("Usage: PLOT <symbol>\n");
                break;
            case CMD_SAVE:
                if (args >= 2) handle_save(&name_table, &symbol_table, arg1);
                else           printf("Usage: SAVE <filename>\n");
                break;
            case CMD_LOAD:
                if (args >= 2) handle_load(&name_table, &symbol_table, arg1);
                else           printf("Usage: LOAD <filename>\n");
                break;
            case CMD_QUIT:
                return 0;
            default:
                printf("Unbekannter Befehl\n");
        }
    }
    return 0;
}
