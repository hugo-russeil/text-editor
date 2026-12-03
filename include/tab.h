/**
 * SPDX-License-Identifier: AGPL-3.0-or-later
 * @file tab.h
 * 
 */

#ifndef TAB_H
#define TAB_H

#include "cursor.h"
#include "file.h"

/**
 * @brief Represents an editor tab.
 */
typedef struct {
    cursor *curs;       /** This tab's cursor */
    editor_file *edf;   /** The file open in this tab */
    unsigned int vp;    /** Viewport offset for this tab.  */
} tab;

extern tab **tabs;      /** Array of all open tabs. */
extern int tab_count;   /** Count of open tabs. */
extern int tab_current; /** Currently focused tab number. */

/**
 * @brief Allocates memory for a new tab and adds it to the array.
 */
void tab_create(void);

/**
 * @brief Switches the currently focused tab to the next in the array.
 */
void tab_next(void);

/**
 * @brief Closes the currently focused tab and frees its allocated memory.
 */
void tab_close(void);

#endif /* TAB_H */
