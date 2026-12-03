/**
 * SPDX-License-Identifier: AGPL-3.0-or-later
 * @file input.h
 * 
 */

#ifndef INPUT_H
#define INPUT_H

#include "tab.h"

/**
 * @brief Reads a raw input from STDIN, and calls on the appropriate function.
 * 
 * @param t Pointer to the currently focused tab.
 */
void handle_input(tab *t);

#endif /* INPUT_H */
