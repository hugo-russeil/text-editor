/**
 * @file tab.c
 * 
 */

#include <stdlib.h>
#include "tab.h"

tab **tabs;
int tab_count = 0;

tab *tab_create(void) {
    if(!tabs) {
        tabs = malloc(sizeof(tab *));
    }

    tabs[tab_count] = malloc(sizeof(tab *));
    tabs[tab_count]->curs = malloc(sizeof(cursor *));
    tabs[tab_count]->curs->col = 1;
    tabs[tab_count]->curs->row = 1;
    tab_count++;
}

void tab_close(tab *tab) {
    return;
}
