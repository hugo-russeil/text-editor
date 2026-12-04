/**
 * SPDX-License-Identifier: AGPL-3.0-or-later
 * @file input.c
 * @brief Implements keyboard input handling.
 */

#include <stdlib.h>
#include <unistd.h>
#include "display.h"
#include "edit.h"
#include "input.h"
#include "tree.h"

static void clamp_cursor(tab *t) {
    if(t->curs->col >= t->edf->lines[t->curs->row - 1 ]->len)
        t->curs->col = (unsigned int)t->edf->lines[t->curs->row - 1 ]->len + 1;
}

static void recenter_on_curs(tab *t) {
    while(t->curs->row >= (t->vp + rows) - 2) {
        t->vp++;
    }
    while(t->curs->row <= t->vp) {
        t->vp--;
    }
}

static char read_input(void) {
    char ch;
    while (read(STDIN_FILENO, &ch, 1) != 1);
    return ch;
}

static void indent (tab *t) {
    unsigned int target = ((t->curs->col - 1) / 4 + 1) * 4 + 1;
    while(t->curs->col < target) {
        insert_char(t->edf, t->curs, ' ');
        t->curs->col++;
    }
}

/* TODO: this is very fragile; refactor. */
static void open_from_user_input(void) {
    char input[32];
    input[0] = '\0';
    int i = 0;
    for(;;) {
        wattron(win_main, A_REVERSE);
        wmove(win_main, rows - 2, 0);
        whline(win_main, ' ', cols);
        mvwprintw(win_main, rows - 2, 0, "File to open: ");
        mvwprintw(win_main, rows - 2, 14, "%s", input);
        wattroff(win_main, A_REVERSE);
        wrefresh(win_main);

        char ch = read_input();
        if(ch == 0x7F) {
            input[i--] = '\0';
            input[i] = '\0';
        } else if(ch == 0x0D) break;
        else {
            input[i++] = ch;
            input[i] = '\0';
        }
    }
    tab_current = tab_count -1;
    tab_create();
    tabs[tab_count - 1]->edf = file_open(input);
    tab_next();
    return;
}

void handle_input(tab *t) {
    char ch = read_input();

    switch(ch & 0xE0) {
        case 0x00:              /* This is a control character. */
            switch(ch) {
                case 0x09:      /* TAB */
                    indent(t);
                break;
                case 0x0D:      /* RETURN */
                    insert_newline(t->edf, t->curs);
                break;
                case 0x0F:      /* ctrl-o */
                    open_from_user_input();
                break;
                case 0x11:      /* ctrl-q */
                    exit(0);
                break;
                case 0x13:      /* ctrl-s */
                    file_save(t->edf);
                break;
                case 0x14:      /* ctrl-t */
                    tab_next();
                break;
                case 0x17:      /* ctrl-w */
                    tab_close();
                    wclear(win_main);
                    wclear(win_tree);
                    draw_tree(".", 0);
                break;
                case 0x1B:      /* ESC */
                    ch = read_input();
                    if (ch == 0x5B) {   /* Check for an escape sequence. */
                        ch = read_input();
                        switch(ch) {
                            case 0x31:  /* Home */
                                if(read_input() == 0x7E)
                                    t->curs->col = 1;
                            break;

                            case 0x33:  /* DEL */
                                if(
                                    read_input() == 0x7E &&
                                    t->curs->col <=
                                    t->edf->lines[t->curs->row - 1]->len
                                )
                                        t->curs->col++;
                                        delete_char(t->edf, t->curs);
                                        t->curs->col--;
                            break;

                            case 0x34:  /* End */
                                if(read_input() == 0x7E)
                                    t->curs->col =
                                        t->edf->lines[t->curs->row - 1]->len + 1;
                            break;

                            case 0x35:  /* pgup */
                                if(read_input() == 0x7E)
                                    if(tabs[tab_current]->vp > 0)
                                        tabs[tab_current]->vp--;
                            break;

                            case 0x36:  /* pgdown */
                                if(read_input() == 0x7E)
                                    tabs[tab_current]->vp++;
                            break;

                            case 0x41:  /* Up arrow */
                                if(t->curs->row > 1) {
                                    t->curs->row--;
                                    clamp_cursor(t);
                                }
                                recenter_on_curs(t);
                            break;

                            case 0x42:  /* Down arrow */
                                if(t->curs->row < t->edf->line_count) {
                                    t->curs->row++;
                                    clamp_cursor(t);
                                }
                                recenter_on_curs(t);
                            break;

                            case 0x43:  /* Right arrow */
                                if(
                                    t->curs->col <= 
                                    t->edf->lines[t->curs->row - 1 ]->len
                                ) t->curs->col++;
                                recenter_on_curs(t);
                            break;

                            case 0x44:  /* Left arrow */
                                if(t->curs->col > 1) t->curs->col--;
                                recenter_on_curs(t);
                            break;

                            case 0x5A:  /* shift-TAB (doesn't work in tty) */
                                tab_next();
                            break;

                            default:
                                /* Do nothing */
                            break;

                        }
                    }
                break;

                default:
                    /* Do nothing */
                break;
            }
        break;

        default:                
            if(ch == 0x7F) {    /* Backspace */
                delete_char(t->edf, t->curs);
                if(t->curs->col > 1) t->curs->col--;
            } else {            /* This is a printable character. */
                insert_char(t->edf, t->curs, ch);
                t->curs->col++;
            }
        break;
    }
}
