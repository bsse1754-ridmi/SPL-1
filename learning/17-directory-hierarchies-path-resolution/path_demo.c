#include "path_tree.h"
#include <assert.h>
#include <stdio.h>
int main(void) {
    PathTree tree; tree_init(&tree);
    int home=tree_add(&tree,0,"home",1);
    int student=tree_add(&tree,home,"student",1);
    int docs=tree_add(&tree,student,"docs",1);
    int report=tree_add(&tree,docs,"report.txt",0);
    assert(home>0 && student>0 && docs>0 && report>0);
    assert(tree_resolve(&tree,0,"/home/student/docs/report.txt")==report);
    assert(tree_resolve(&tree,student,"./docs/../docs/report.txt")==report);
    assert(tree_resolve(&tree,docs,"../../student/docs")==docs);
    assert(tree_resolve(&tree,docs,"../../../home/student/docs")==docs);
    assert(tree_resolve(&tree,0,"/home/student/unknown")==-1);
    assert(tree_resolve(&tree,0,"/home/student/docs/report.txt/")==-1);
    assert(tree_add(&tree,docs,"report.txt",0)==-1);
    puts("Learning 17: absolute and relative path resolution PASS");
    puts("Traversal (., ..), duplicate rejection and invalid path checks PASS");
    return 0;
}
