#include "fs_check.h"
#include <string.h>
void checkfs_init(CheckFS *fs) {
    if (!fs) return;
    memset(fs,0,sizeof(*fs));
    for(int i=0;i<CHECK_INODES;++i) for(int j=0;j<CHECK_DIRECT;++j) fs->inodes[i].blocks[j]=-1;
    fs->bitmap[0]=1; // reserved metadata block
}
CheckReport checkfs_scan(const CheckFS *fs) {
    CheckReport r={0,0,0,0,0};
    if(!fs) { r.invalid_pointers=1; return r; }
    int references[CHECK_BLOCKS]={0};
    references[0]=1;
    for(int i=0;i<CHECK_INODES;++i) {
        const CheckInode *ino=&fs->inodes[i];
        if(!ino->used) continue;
        if(ino->size<0 || ino->size>CHECK_DIRECT*512) ++r.invalid_sizes;
        for(int j=0;j<CHECK_DIRECT;++j) {
            int block=ino->blocks[j];
            if(block==-1) continue;
            if(block<=0 || block>=CHECK_BLOCKS) {++r.invalid_pointers;continue;}
            if(++references[block]>1) ++r.duplicate_references;
        }
    }
    for(int b=0;b<CHECK_BLOCKS;++b) {
        if(references[b] && !fs->bitmap[b]) ++r.missing_bitmap_bits;
        if(!references[b] && fs->bitmap[b]) ++r.orphan_bitmap_bits;
    }
    return r;
}
int checkfs_ok(CheckReport r) {
    return !r.missing_bitmap_bits && !r.orphan_bitmap_bits && !r.duplicate_references && !r.invalid_pointers && !r.invalid_sizes;
}
