#include "path_tree.h"
#include <string.h>
#include <ctype.h>
void tree_init(PathTree *tree) {
    if (!tree) return;
    memset(tree, 0, sizeof(*tree));
    tree->nodes[0].in_use = 1;
    tree->nodes[0].is_directory = 1;
    tree->nodes[0].parent = 0;
    strcpy(tree->nodes[0].name, "/");
}
int tree_add(PathTree *tree, int parent, const char *name, int is_directory) {
    if (!tree || !name || parent < 0 || parent >= TREE_MAX_NODES ||
        !tree->nodes[parent].in_use || !tree->nodes[parent].is_directory) return -1;
    size_t len = strlen(name);
    if (!len || len >= TREE_NAME_CAP || !strcmp(name,".") || !strcmp(name,"..")) return -1;
    for (size_t i=0; i<len; ++i) if (name[i]=='/' || (unsigned char)name[i] < 32) return -1;
    int first_free=-1;
    for (int i=1; i<TREE_MAX_NODES; ++i) {
        if (tree->nodes[i].in_use && tree->nodes[i].parent==parent && !strcmp(tree->nodes[i].name,name)) return -1;
        if (!tree->nodes[i].in_use && first_free<0) first_free=i;
    }
    if (first_free<0) return -1;
    TreeNode *n=&tree->nodes[first_free];
    memcpy(n->name,name,len+1);
    n->parent=parent; n->is_directory=!!is_directory; n->in_use=1;
    return first_free;
}
int tree_resolve(const PathTree *tree, int cwd, const char *path) {
    if (!tree || !path || !*path || cwd<0 || cwd>=TREE_MAX_NODES || !tree->nodes[cwd].in_use) return -1;
    int cur = path[0]=='/' ? 0 : cwd;
    const char *p=path;
    while (*p) {
        while (*p=='/') ++p;
        if (!*p) break;
        const char *start=p;
        while (*p && *p!='/') ++p;
        size_t len=(size_t)(p-start);
        if (len==1 && start[0]=='.') continue;
        if (len==2 && start[0]=='.' && start[1]=='.') {
            if (!tree->nodes[cur].is_directory) return -1;
            cur=tree->nodes[cur].parent; continue;
        }
        if (!tree->nodes[cur].is_directory || len>=TREE_NAME_CAP) return -1;
        int found=-1;
        for (int i=1; i<TREE_MAX_NODES; ++i)
            if (tree->nodes[i].in_use && tree->nodes[i].parent==cur && strlen(tree->nodes[i].name)==len &&
                memcmp(tree->nodes[i].name,start,len)==0) {found=i; break;}
        if (found<0) return -1;
        cur=found;
    }
    if (p>path && p[-1]=='/' && !tree->nodes[cur].is_directory) return -1;
    return cur;
}
