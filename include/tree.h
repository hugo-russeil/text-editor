/**
 * SPDX-License-Identifier: AGPL-3.0-or-later
 * @file tree.h
 * 
 */

#ifndef TREE_H
#define TREE_H

/**
 * @brief Recursively draws a tree-like list of files in path and all subdirs.
 * 
 * @param path Path to the directory to start listing files from.
 * @param level Current recursion depth; used to indent subdirs appropriately.
 */
void draw_tree(const char *path, int level);

#endif /* TREE_H */