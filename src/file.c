/**
 * SPDX-License-Identifier: AGPL-3.0-or-later
 * @file file.c
 * 
 */

#define _POSIX_C_SOURCE 200809L

#include <stdlib.h>
#include <string.h>
#include <ncurses.h>
#include "file.h"

static void new_line(editor_file *edf) {
    if ((size_t)edf->line_count >= edf->line_cap) {
        if(!edf->line_cap) edf->line_cap = 8;
        else edf->line_cap *= 2;
        edf->lines = realloc(edf->lines, edf->line_cap * sizeof(line *));
    }
    edf->line_count++;
}

editor_file *file_create(void) {
    editor_file *ed_file = malloc(sizeof *ed_file);
    
    ed_file->path = NULL;
    ed_file->edited = false;
    ed_file->line_count = 0;
    ed_file->line_cap = 1;

    ed_file->lines = malloc(ed_file->line_cap * sizeof(line *));
    ed_file->lines[ed_file->line_count] = malloc(sizeof(line));
    ed_file->lines[ed_file->line_count]->data = malloc(1);
    ed_file->lines[ed_file->line_count]->data[0] = '\0';
    ed_file->lines[ed_file->line_count]->len = 0;
    ed_file->lines[ed_file->line_count]->cap = 1;
    ed_file->line_count++;

    return ed_file;
}

editor_file *file_open(char *path) {
    editor_file *ed_file = malloc(sizeof *ed_file);

    FILE *fp = fopen(path, "r");
    if (!fp) {
        ed_file = file_create();
        ed_file->path = strdup(path);
        return ed_file;
    }

    ed_file->path = strdup(path);
    ed_file->edited = false;
    ed_file->lines = NULL;
    ed_file->line_count = 0;
    ed_file->line_cap = 0;

    char *inp_line = NULL;
    size_t linecap = 0;

    bool tnl = 0;   /* Tracks trailing newline. */

    while (getline(&inp_line, &linecap, fp) != -1) {
        new_line(ed_file);

        size_t len = strlen(inp_line);
        if (len > 0 && inp_line[len - 1] == '\n') {
            inp_line[--len] = '\0';
            tnl = 1;
        } else { tnl = 0; }

        line *new = malloc(sizeof(line));
        new->data = malloc(len + 1);
        memcpy(new->data, inp_line, len + 1);
        new->len = len;
        new->cap = len + 1;

        ed_file->lines[ed_file->line_count - 1] = new;
    }

    if (tnl) {  /* Adds trailing newline. */
        new_line(ed_file);
        ed_file->lines[ed_file->line_count - 1] = malloc(sizeof(line));
        ed_file->lines[ed_file->line_count - 1]->data = malloc(1);
        ed_file->lines[ed_file->line_count - 1]->data[0] = '\0';
        ed_file->lines[ed_file->line_count - 1]->len = 0;
        ed_file->lines[ed_file->line_count - 1]->cap = 1;
    }

    if (ed_file->line_count == 0) { /* Ensure editor file is not empty. */
        new_line(ed_file);
        ed_file->lines[0] = malloc(sizeof(line));
        ed_file->lines[0]->data = malloc(1);
        ed_file->lines[0]->data[0] = '\0';
        ed_file->lines[0]->len = 0;
        ed_file->lines[0]->cap = 1;
    }

    fclose(fp);
    free(inp_line);
    return ed_file;
}

void file_save(editor_file *edf) {
    if(!edf->path) {
        /* TODO: Pass to save-as operation */
        return;
    }

    FILE *fp = fopen(edf->path, "w+");
    if (!fp) {
        return; 
    }

    for(size_t i = 0; i < edf->line_count - 1; i++) {
        fprintf(fp, "%s\n", edf->lines[i]->data);
    } fprintf(fp, "%s", edf->lines[edf->line_count - 1]->data);
    fclose(fp);

    edf->edited = false;
    return;
}

void file_destroy(editor_file *edf) {

    for(unsigned int i = 0; i < edf->line_count; i++) {
        free(edf->lines[i]->data);
        free(edf->lines[i]);
    }
    free(edf->path);
    free(edf->lines);
    free(edf);
    return;
}
