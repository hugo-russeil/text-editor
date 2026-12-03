/**
 * SPDX-License-Identifier: AGPL-3.0-or-later
 * @file display.h
 */

#ifndef DISPLAY_H
#define DISPLAY_H

#include <ncurses.h>
#include "tab.h"

extern WINDOW *win_main;    /** Main window (editor). */
extern WINDOW *win_tree;    /** Side window (explorer/tree). */
extern int rows;            /** Count of rows in the current terminal. */
extern int cols;            /** Count of columns in the current terminal. */

/**
 * @brief Sets terminal to raw mode, and prepares the display's layout.
 */
void init_display(void);

/**
 * @brief Draws the currently open tab's content and the explorer on the side.
 * 
 * @param t Pointer to the currently focused tab.
 */
void draw_display(tab *t);

#endif /* DISPLAY_H */
