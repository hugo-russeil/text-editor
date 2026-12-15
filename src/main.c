/**
 * SPDX-License-Identifier: AGPL-3.0-or-later
 * @file main.c
 * @brief main entrypoint for the program.
 */

#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <errno.h>
#include <ncurses.h>

#include "display.h"
#include "file.h"
#include "input.h"
#include "tab.h"
#include "tree.h"

int main(int argc, char **argv) {
    init_display();
    tab_create();

    if(argc > 1) {
        struct stat s;
        int ret = stat(argv[1], &s);
        if((!ret) && S_ISREG(s.st_mode)) tabs[0]->edf = file_open(argv[1]);
        else if(ret && errno == ENOENT) tabs[0]->edf = file_open(argv[1]);
        refresh();
    } else {
        tabs[0]->edf = file_create();
    }
    tab_current = 0;

    draw_display(tabs[tab_current]);
    draw_tree(".", 0);
    doupdate();

    for(;;) {
        draw_display(tabs[tab_current]);
        handle_input(tabs[tab_current]);
    }

    return 0;
}
