#include "inode_table.h"
#include <stdio.h>
#include <string.h>
int main(void) {
    InodeTable t,again; uint32_t n=0;
    inode_table_init(&t);
    if(!inode_table_create(&t,1,"report.txt",&n)) return 1;
    printf("Created inode: %u\n",n);
    if(!inode_table_resize(&t,n,1536)) return 1;
    if(!inode_table_save(&t,INODE_PATH)) return 1;
    inode_table_init(&again);
    if(!inode_table_load(&again,INODE_PATH)) return 1;
    const InodeRecord *r=inode_table_get(&again,n);
    if(!r || r->size!=1536 || strcmp(r->name,"report.txt")) return 1;
    printf("Reloaded inode %u: %s, %u bytes\n",r->number,r->name,r->size);
    printf("Persistence: PASS\n");
    if(inode_table_create(&again,1,"report.txt",&n)) return 1;
    printf("Duplicate name rejected: PASS\n");
    return 0;
}
