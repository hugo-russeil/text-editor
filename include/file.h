/**
 * SPDX-License-Identifier: AGPL-3.0-or-later
 * @file file.h
 * 
 */

#ifndef FILE_H
#define FILE_H

#include <stdio.h>
#include <stdbool.h>

typedef struct {
    char *data;     /** Text contained in this line. */
    size_t cap;     /** Memory capacity of this line. */
    size_t len;     /** Length of the line's valid content. */
} line;

/**
 * @brief Represents a file open in the editor.
 */
typedef struct {
    char *path;         /** Path to the file on disk. */
    line **lines;       /** Lines contained in this file. */
    size_t line_count;  /** Number of lines in this file. */
    size_t line_cap;    /** Memory capacity of this file. */
    bool edited;        /** Tracks wether file was edited since last save. */
} editor_file;


editor_file *file_create(void);

editor_file *file_open(char *path);

void file_save(editor_file *edf);

/**
 * @brief Destroys a file and frees the allocated memory.
 *
 * @param edf Pointer to the file of which to free the allocated memory.
 */
void file_destroy(editor_file *edf);

#endif /* FILE_H */
