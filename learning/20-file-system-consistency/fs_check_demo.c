#include "fs_check.h"
#include <assert.h>
#include <stdio.h>
int main(void) {
    CheckFS fs;checkfs_init(&fs);
    fs.inodes[1].used=1;
    fs.inodes[1].size=1024;
    fs.inodes[1].blocks[0]=2;
    fs.inodes[1].blocks[1]=3;
    fs.bitmap[2]=fs.bitmap[3]=1;
    assert(checkfs_ok(checkfs_scan(&fs)));
    fs.bitmap[3]=0; // missing allocation bit
    CheckReport r=checkfs_scan(&fs);
    assert(r.missing_bitmap_bits==1 && !checkfs_ok(r));
    fs.bitmap[3]=1;
    fs.inodes[2].used=1;
    fs.inodes[2].blocks[0]=2; // duplicate ownership
    r=checkfs_scan(&fs);
    assert(r.duplicate_references==1);
    fs.inodes[2].blocks[0]=-1;
    fs.bitmap[6]=1; // allocated but unreferenced
    r=checkfs_scan(&fs);
    assert(r.orphan_bitmap_bits==1);
    fs.bitmap[6]=0;
    assert(checkfs_ok(checkfs_scan(&fs)));
    puts("Learning 20: clean metadata PASS");
    puts("Missing bitmap bit, duplicate block and orphan allocation detected PASS");
    return 0;
}
