/**
 * SPDX-License-Identifier: AGPL-3.0-or-later
 * @file tree.c
 * @brief Implements listing of current dir content in tree format.
 */

#include <stdio.h> 
#include <string.h>
#include <dirent.h>
#include <ncurses.h>
#include <libgen.h>
#include "display.h" 
#include "tree.h"

void draw_tree(const char *path, int level) {
    DIR *d = opendir(path);
    if(d == NULL) return;
    struct dirent * dir;

    const char *current = basename(tabs[tab_current]->edf->path);

    wprintw(win_tree, "%s\n", path);

    while ((dir = readdir(d)) != NULL) {
        if(dir->d_name[0] == '.') continue; /* TODO: make this a setting. */

        for(int i = 0; i < level; i++) {
            wprintw(win_tree, "  ");
        }

        if(dir->d_type != 4) {
            if(strcmp(dir->d_name, current) == 0) {
                wattron(win_tree, A_REVERSE);
            }
            wprintw(win_tree, "  %s\n", dir->d_name);
            wattroff(win_tree, A_REVERSE);
        } else if(dir->d_type == 4) {
            wprintw(win_tree, "  ");
            char d_path[256];
            snprintf(d_path, 256, "%s", dir->d_name);
            draw_tree(d_path, level + 1);
        }
    }
    closedir(d);

    wrefresh(win_tree);
}
