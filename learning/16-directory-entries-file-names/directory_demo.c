#include "directory.h"
#include <stdio.h>
int main(void) {
    Directory d,loaded; uint32_t inode=0;
    dir_init(&d);
    if(!dir_add(&d,"report.txt",5) || !dir_add(&d,"notes.txt",8)) return 1;
    if(dir_add(&d,"report.txt",9) || dir_add(&d,"../bad",7)) return 1;
    printf("Duplicate/invalid names rejected: PASS\n");
    if(!dir_rename(&d,"report.txt","final.txt")) return 1;
    if(!dir_save(&d,DIR_PATH)) return 1;
    dir_init(&loaded);
    if(!dir_load(&loaded,DIR_PATH)) return 1;
    if(!dir_lookup(&loaded,"final.txt",&inode) || inode!=5) return 1;
    printf("Reloaded final.txt -> inode %u\n",inode);
    if(dir_lookup(&loaded,"report.txt",&inode)) return 1;
    if(!dir_remove(&loaded,"notes.txt") || dir_lookup(&loaded,"notes.txt",&inode)) return 1;
    printf("Rename, lookup, removal, persistence: PASS\n");
    return 0;
}
