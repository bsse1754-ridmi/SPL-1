#ifndef LEARNING17_PATH_TREE_H
#define LEARNING17_PATH_TREE_H
#include <stddef.h>
#define TREE_MAX_NODES 24
#define TREE_NAME_CAP 32
typedef struct { char name[TREE_NAME_CAP]; int parent; int is_directory; int in_use; } TreeNode;
typedef struct { TreeNode nodes[TREE_MAX_NODES]; } PathTree;
void tree_init(PathTree *tree);
int tree_add(PathTree *tree, int parent, const char *name, int is_directory);
int tree_resolve(const PathTree *tree, int cwd, const char *path);
#endif
