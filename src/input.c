/**
 * @file input.c
 * @brief Implements keyboard input handling.
 */

#include <stdlib.h>
#include <unistd.h>
#include "edit.h"
#include "input.h"

static void clamp_cursor(tab *tab) {
    if( tab->curs->col >= tab->edf->lines[tab->curs->row - 1 ]->len) 
        tab->curs->col = tab->edf->lines[tab->curs->row - 1 ]->len + 1;
}

static char read_input(void) {
    char ch;
    while (read(STDIN_FILENO, &ch, 1) != 1);
    return ch;
}

void handle_input(tab *tab) {
    char ch = read_input();

    switch(ch & 0xE0) {
        case 0x00:              /* This is a control character. */
            switch(ch) {
                case 0x0D:      /* RETURN */
                    insert_newline(tab->edf, tab->curs);
                break;
                case 0x11:      /* ctrl-q */
                    exit(0);
                break;
                case 0x13:      /* ctrl-s */
                    file_save(tab->edf);
                break;
                case 0x1B:      /* ESC */
                    ch = read_input();
                    if (ch == '[') {    /* Check for an escape sequence. */
                        ch = read_input();
                        switch(ch) {
                            case 0x41:  /* Up arrow */
                                if(tab->curs->row > 1) {
                                    tab->curs->row--;
                                    clamp_cursor(tab);
                                }

                            break;

                            case 0x42:  /* Down arrow */
                                if(tab->curs->row < tab->edf->line_count) {
                                    tab->curs->row++;
                                    clamp_cursor(tab);
                                }
                            break;

                            case 0x43:  /* Right arrow */
                                if(
                                    tab->curs->col <= 
                                    tab->edf->lines[tab->curs->row - 1 ]->len
                                ) tab->curs->col++;
                            break;

                            case 0x44:  /* Left arrow */
                                if(tab->curs->col > 1) tab->curs->col--;
                            break;

                            default:
                                /* Do nothing */
                            break;

                        }
                    }
                break;
            }
        break;
        
        default:                /* This is a printable character. */
            if(ch == 0x7F) {    /* Backspace */
                delete_char(tab->edf, tab->curs);
                if(tab->curs->col > 1) tab->curs->col--;
            } else {
                insert_char(tab->edf, tab->curs, ch);
                tab->curs->col++;
            }
        break;
    }
}
