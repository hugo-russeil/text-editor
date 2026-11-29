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

extern tab **tabs;
extern int tab_count;
extern int tab_current;

void tab_create(void);
void tab_next(void);
void tab_close(tab *t);

#endif /* TAB_H */
