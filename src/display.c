/**
 * SPDX-License-Identifier: AGPL-3.0-or-later
 * @file display.c
 * 
 */

#include <stdlib.h>
#include <string.h>
#include <termios.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <libgen.h>
#include "display.h"
#include "tree.h"

struct termios original_termios;
struct winsize ws;
WINDOW *win_main, *win_tree;

int rows, cols;

/***********************************************************
*                    Helper definitions                    *
***********************************************************/

static void restore_terminal(void) {
    endwin();
    tcsetattr(STDIN_FILENO, TCSANOW, &original_termios);
    curs_set(1);
}

static void enable_raw_mode(void) {
    tcgetattr(STDIN_FILENO, &original_termios);
    atexit(restore_terminal);
    struct termios raw = original_termios;
    raw.c_iflag &= ~(BRKINT | ICRNL | INPCK | ISTRIP | IXON);
    raw.c_oflag &= ~(OPOST);
    raw.c_cflag |= (CS8);
    raw.c_lflag &= ~(ECHO | ICANON | IEXTEN | ISIG);
    raw.c_cc[VMIN] = 0;
    raw.c_cc[VTIME] = 1;
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
}

/***********************************************************
*                   Function definitions                   *
***********************************************************/

void init_display(void) {
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws);
    rows = ws.ws_row;
    cols = ws.ws_col;

    enable_raw_mode();
    initscr();
    curs_set(0);
    start_color();
    init_pair(1, COLOR_BLACK, COLOR_WHITE);

    win_main = newwin(rows - 1, cols - 20, 1, 20);
    win_tree = newwin(rows - 1, 20, 1, 0);
    wrefresh(win_main);
    wrefresh(win_tree);
}

void draw_display(tab *tab) {
    unsigned int vp = tab->vp;
    int tab_offset = 0;
    for(int i = 0; i < tab_count; i++) {
        if(i == tab_current) wattron(win_main, A_REVERSE);
        const char *file_name = basename(tabs[i]->edf->path);
        mvwprintw(win_main, 0, tab_offset, "|  %s  |", file_name);
        wattroff(win_main, A_REVERSE);
        tab_offset += strlen(file_name) + 5;
    }

    for(int i = vp; i < tab->edf->line_count; i++) {
        unsigned int offset = (i + 1) - (vp);

        char *lnnb = malloc(sizeof(char *) * 10);
        sprintf(lnnb, "%d ", i + 1);
        int len = strlen(lnnb);
        mvwprintw(win_main, offset, 1, "     ");
        mvwprintw(win_main, offset, 5 - len, lnnb);   /* Number lines. */

        mvwprintw(win_main, offset, 5, "%s ", tab->edf->lines[i]->data);
        wclrtoeol(win_main);

        free(lnnb);
    }

    /* Clear last line. */
    mvwprintw(win_main, tab->edf->line_count + 1 - vp, 1, "");
    wclrtoeol(win_main);

    /* Display cursor. */
    chtype ch = mvwinch(win_main, tab->curs->row - (vp), tab->curs->col + 4);
    wattron(win_main, A_REVERSE);
    mvwaddch(win_main, tab->curs->row  - (vp), tab->curs->col + 4, ch);
    wattroff(win_main, A_REVERSE);

    wattron(win_main, A_REVERSE);
    wmove(win_main, rows - 2, 0);
    whline(win_main, ' ', cols);
    mvwprintw(win_main, rows - 2, 0, "%s", tab->edf->path);
    if(tab->edf->edited)
        mvwprintw(win_main, rows - 2, strlen(tab->edf->path) + 1, "*");
    mvwprintw(win_main, rows - 2, cols - 35, "ln %d", tab->curs->row);
    mvwprintw(win_main, rows - 2, cols - 27, "cl %d", tab->curs->col);
    wattroff(win_main, A_REVERSE);

    wrefresh(win_main);

    refresh();
}
