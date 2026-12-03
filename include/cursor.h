/**
 * SPDX-License-Identifier: AGPL-3.0-or-later
 * @file cursor.h
 * 
 */

#ifndef CURSOR_H
#define CURSOR_H

/**
 * @brief Represents the cursor in an open tab.
 */
typedef struct {
    unsigned int row;   /** Cursor's current row. */
    unsigned int col;   /** Cursor's current column. */
} cursor;

#endif /* CURSOR_H */
