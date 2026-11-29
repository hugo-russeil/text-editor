/**
 * SPDX-License-Identifier: AGPL-3.0-or-later
 * @file edit.h
 */

#ifndef EDIT_H
#define EDIT_H

#include "cursor.h"
#include "file.h"

/**
 * @brief Inserts a new line into file after the cursor.
 * 
 * @param edf Pointer to the editor file to write to.
 * @param curs Pointer to the cursor.
 */
void insert_newline(editor_file *edf, cursor *curs);

void delete_line(editor_file *edf, cursor *curs);

/**
 * @brief Writes character to file at cursor pos.
 * 
 * @param edf Pointer to the editor file to write to.
 * @param curs Pointer to the cursor.
 * @param ch The character to be written.
 */
void insert_char(editor_file *edf, cursor *curs, char ch);

void delete_char(editor_file *edf, cursor *curs);

#endif /* EDIT_H */
