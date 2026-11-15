/**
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
} tab;

extern tab **tabs;
extern int tab_count;

tab *tab_create(void);
void tab_close(tab *tab);

#endif /* TAB_H */
