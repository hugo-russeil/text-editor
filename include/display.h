/**
 * SPDX-License-Identifier: AGPL-3.0-or-later
 * @file display.h
 */

#ifndef DISPLAY_H
#define DISPLAY_H

#include <ncurses.h>
#include "tab.h"

extern WINDOW *win_main, *win_tree;
extern unsigned int vp; /** Viewport offset.  */

void init_display(void);
void draw_display(tab *tab);

#endif /* DISPLAY_H */
