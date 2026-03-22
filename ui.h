#ifndef UI_H
#define UI_H

#include "types.h"

/* Map command string (e.g. "ADD") to Command enum value */
Command get_command(const char* cmd);

/* Print the interactive command menu */
void show_menu(void);

#endif /* UI_H */
