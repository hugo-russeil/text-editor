/**
 * SPDX-License-Identifier: AGPL-3.0-or-later
 * @file tab.c
 * 
 */

#include <stdlib.h>
#include <string.h>
#include "display.h"
#include "tab.h"
#include "tree.h"

tab **tabs;
int tab_count = 0;
int tab_current;

void tab_create(void) {
    tabs = realloc(tabs, (tab_count + 1) * sizeof(tab *));

    tabs[tab_count] = malloc(sizeof(tab));
    tabs[tab_count]->curs = malloc(sizeof(cursor));
    tabs[tab_count]->curs->col = 1;
    tabs[tab_count]->curs->row = 1;
    tabs[tab_count]->vp = 0;
    tab_count++;
    return;
}

void tab_next(void) {
    if (tab_current < tab_count - 1) {
        tab_current ++;
    } else tab_current = 0;

    wclear(win_main);
    wclear(win_tree);
    draw_tree(".", 0);

    return;
}

void tab_close(void) {
    if(tab_count > 1) {
        int t = tab_current;
        /* TODO: correctly free file. */
        free(tabs[t]->curs);
        free(tabs[t]);
        memmove(
            &tabs[t],
            &tabs[t + 1],
            (tab_count - t - 1) * sizeof(tab *)
        );
        tab_count--;
        if (tab_current >= tab_count) tab_current = tab_count - 1;
    } else exit(0);
    return;
}
