/**
 * @file input.c
 * @brief Implements keyboard input handling.
 */

#include <stdlib.h>
#include <unistd.h>
#include "display.h"
#include "edit.h"
#include "input.h"

static void clamp_cursor(tab *t) {
    if(t->curs->col >= t->edf->lines[t->curs->row - 1 ]->len)
        t->curs->col = (unsigned int)t->edf->lines[t->curs->row - 1 ]->len + 1;
}

static char read_input(void) {
    char ch;
    while (read(STDIN_FILENO, &ch, 1) != 1);
    return ch;
}

void handle_input(tab *t) {
    char ch = read_input();

    switch(ch & 0xE0) {
        case 0x00:              /* This is a control character. */
            switch(ch) {
                case 0x09:      /* TAB */
                    if(t->curs->col - 1 == 0 || (t->curs->col - 1) % 4 == 0) {
                        for(int i = 0; i < 4; i++) {
                            insert_char(t->edf, t->curs, ' ');
                            t->curs->col++;
                        }
                    } else {
                        while((t->curs->col - 1) % 4 != 0) {
                            insert_char(t->edf, t->curs, ' ');
                            t->curs->col++;
                        }
                    }
                break;
                case 0x0D:      /* RETURN */
                    insert_newline(t->edf, t->curs);
                break;
                case 0x11:      /* ctrl-q */
                    exit(0);
                break;
                case 0x13:      /* ctrl-s */
                    file_save(t->edf);
                break;
                case 0x1B:      /* ESC */
                    ch = read_input();
                    if (ch == 0x5B) {   /* Check for an escape sequence. */
                        ch = read_input();
                        switch(ch) {
                            case 0x35:  /* pgup */
                                if(read_input() == 0x7E)
                                    if(vp > 0) vp--;
                            break;

                            case 0x36:  /* pgdown */
                                if(read_input() == 0x7E)
                                    vp++;
                            break;

                            case 0x41:  /* Up arrow */
                                if(t->curs->row > 1) {
                                    t->curs->row--;
                                    clamp_cursor(t);
                                }

                            break;

                            case 0x42:  /* Down arrow */
                                if(t->curs->row < t->edf->line_count) {
                                    t->curs->row++;
                                    clamp_cursor(t);
                                }
                            break;

                            case 0x43:  /* Right arrow */
                                if(
                                    t->curs->col <= 
                                    t->edf->lines[t->curs->row - 1 ]->len
                                ) t->curs->col++;
                            break;

                            case 0x44:  /* Left arrow */
                                if(t->curs->col > 1) t->curs->col--;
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
        
        default:                /* This is a printable character. */
            if(ch == 0x7F) {    /* Backspace */
                delete_char(t->edf, t->curs);
                if(t->curs->col > 1) t->curs->col--;
            } else {
                insert_char(t->edf, t->curs, ch);
                t->curs->col++;
            }
        break;
    }
}
