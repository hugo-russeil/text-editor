/**
 * @file
 * 
 */

#include <stdlib.h>
#include <string.h>
#include "edit.h"

/***********************************************************
*                    Helper definitions                    *
***********************************************************/

static void new_line(editor_file *edf) {
    if ((size_t)edf->line_count >= edf->line_cap) {
        if(!edf->line_cap) edf->line_cap = 8;
        else edf->line_cap *= 2;
        edf->lines = realloc(edf->lines, edf->line_cap * sizeof(line *));
    }
    edf->lines[edf->line_count] = malloc(sizeof(line));
    edf->line_count++;
    
    return;
}

static void cat(line *dst, line *src) {
    while(dst->cap < (dst->len + src->len)) {
        if(!dst->cap) dst->cap = 8;
        else dst->cap *= 2;
        dst->data = realloc(dst->data, dst->cap * sizeof(char *));
    }

    memmove(
        dst->data + dst->len,
        src->data,
        src->len
    );

    dst->len += src->len;
    return;
}

/***********************************************************
*                   Function definitions                   *
***********************************************************/

void insert_newline(editor_file *edf, cursor *curs) {
    int r = curs->row;
    int c = curs->col;

    memmove(
        edf->lines + r + 1, 
        edf->lines + r, 
        (edf->line_count - r) * sizeof(*edf->lines)
    );

    edf->lines[r] = malloc(sizeof(line));
    edf->lines[r]->data = malloc(1);
    edf->lines[r]->data[0] = '\0';
    edf->lines[r]->len = 0;
    edf->lines[r]->cap = 0;
    edf->lines[r]->cap = 8;
    edf->line_count++;

    /* If cursor not at eol, shift everything after it to new line. */
    if(c <= edf->lines[r - 1]->len) {
        size_t tail_len = edf->lines[r - 1]->len - c + 1;
        free(edf->lines[r]->data);
        edf->lines[r]->data = malloc(tail_len + 1);

        memmove(
            edf->lines[r]->data,
            edf->lines[r - 1]->data + c - 1,
            tail_len
        );
        memset(
            edf->lines[r - 1]->data + c - 1,
            0, 
            edf->lines[r - 1]->len - c + 1
        );
        edf->lines[r]->data[tail_len] = '\0';
        edf->lines[r]->len = tail_len;
        edf->lines[r]->cap = tail_len + 1;

        edf->lines[r - 1]->data[c - 1] = '\0';
        edf->lines[r - 1]->len = c - 1;
    }

    curs->row++;
    curs->col = 1;

    return;
}

void delete_line(editor_file *edf, cursor *curs) {
    if(curs->row == 1) return;

    curs->row--;
    curs->col = edf->lines[curs->row - 1]->len + 2;
    cat(edf->lines[curs->row - 1], edf->lines[curs->row]);

    int r = curs->row;
    memmove(
        edf->lines + r, 
        edf->lines + r + 1, 
        (edf->line_count - r - 1) * sizeof(*edf->lines)
    );
    edf->line_count--;

    return;
}

void insert_char(editor_file *edf, cursor *curs, char ch) {
    int r = curs->row;
    int c = curs ->col;
    line *ln = edf->lines[r - 1];

    if(ln->len >= ln->cap) {
        if(!ln->cap) ln->cap = 8;
        else ln->cap *= 2;
        char *new = malloc(sizeof(char) * ln->cap);
        memmove(new, ln->data, ln->len + 1);
        free(ln->data);
        ln->data = new;
    }

    if(c <= ln->len) {
        memmove(ln->data + c, ln->data + (c - 1),  (ln->len - c + 2) * sizeof(char));
        ln->data[c - 1] = ch;
        ln->len++;
    } else {
        ln->data[c - 1] = ch;
        ln->data[c] = '\0';
        ln->len++;
    }
    return;
}

void delete_char(editor_file *edf, cursor *curs) {
    if(curs->col == 1) {
        delete_line(edf, curs);
        return;
    }
    int r = curs->row;
    int c = curs ->col;

    line *ln = edf->lines[r - 1];

    if(ln->len) {
        memmove(ln->data + (c - 2), ln->data + (c - 1),  (ln->len - c + 2) * sizeof(char));
        ln->len--;
    }

    return;
}
