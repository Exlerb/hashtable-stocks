#include <stdio.h>
#include <string.h>
#include "ui.h"

Command get_command(const char* cmd) {
    if (strcmp(cmd, "ADD")    == 0) return CMD_ADD;
    if (strcmp(cmd, "DEL")    == 0) return CMD_DEL;
    if (strcmp(cmd, "IMPORT") == 0) return CMD_IMPORT;
    if (strcmp(cmd, "SEARCH") == 0) return CMD_SEARCH;
    if (strcmp(cmd, "PLOT")   == 0) return CMD_PLOT;
    if (strcmp(cmd, "SAVE")   == 0) return CMD_SAVE;
    if (strcmp(cmd, "LOAD")   == 0) return CMD_LOAD;
    if (strcmp(cmd, "QUIT")   == 0) return CMD_QUIT;
    return CMD_UNKNOWN;
}

void show_menu(void) {
    printf("\nADD    <symbol> <name> <wkn>\n");
    printf("DEL    <name|symbol>\n");
    printf("IMPORT <symbol>\n");
    printf("SEARCH <name|symbol>\n");
    printf("PLOT   <symbol>\n");
    printf("SAVE   <filename>\n");
    printf("LOAD   <filename>\n");
    printf("QUIT\n> ");
}
