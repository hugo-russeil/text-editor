/**
 * SPDX-License-Identifier: AGPL-3.0-or-later
 * @file main.c
 * @brief main entrypoint for the program.
 */

#include <stdio.h>
#include <ncurses.h>

#include "display.h"
#include "file.h"
#include "input.h"
#include "tab.h"

int main(int argc, char **argv) {
    init_display();
    tab_create();

    if(argc > 1) {
        tabs[0]->edf = file_open(argv[1]);
        refresh();
    } else {
        tabs[0]->edf = file_create();
    }

    draw_display(tabs[0]);
    doupdate();

    for(;;) {
        draw_display(tabs[0]);
        handle_input(tabs[0]);
    }

    return 0;
}
