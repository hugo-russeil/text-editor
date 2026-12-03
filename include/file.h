/**
 * SPDX-License-Identifier: AGPL-3.0-or-later
 * @file file.h
 * 
 */

#ifndef FILE_H
#define FILE_H

#include <stdio.h>
#include <stdbool.h>

/**
 * @brief Represents a signle line of the open file.
 */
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
    line **lines;       /** Array of lines contained in this file. */
    size_t line_count;  /** Number of lines in this file. */
    size_t line_cap;    /** Memory capacity of this file. */
    bool edited;        /** Tracks wether file was edited since last save. */
} editor_file;

/**
 * @brief Creates an empty editor file.
 * @return A malloc'd pointer to the created editor_file.
 */
editor_file *file_create(void);

/**
 * @brief Creates an editor_file pre-filled with the specified file's content.
 * @details 
 *      If a file doesn't exist at the specified path, calls file_create() and
 *      sets path as the new file's path.
 * 
 * @param path The path to the file to open in the editor.
 * @return A malloc'd pointer to the created editor_file.
 */
editor_file *file_open(char *path);

/**
 * @brief Writes the content of the specified file to its path on disk.
 * @details If the specified edf's path is NULL, returns immediatly.
 *
 * @param edf Pointer to the file to save.
 */
void file_save(editor_file *edf);

/**
 * @brief Destroys a file and frees the allocated memory.
 *
 * @param edf Pointer to the file of which to free the allocated memory.
 */
void file_destroy(editor_file *edf);

#endif /* FILE_H */
