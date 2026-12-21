#include "file_lifecycle.h"
#include <stdio.h>
#include <assert.h>
int main(void) {
    MiniFS fs; fs_init(&fs);
    int report=fs_create(&fs,"report.txt");
    assert(report>=0);
    int first_block=fs.entries[report].block;
    assert(fs_create(&fs,"report.txt")==-1);
    assert(fs_create(&fs,"../bad")==-1);
    assert(fs_create(&fs,"notes.txt")>=0);
    assert(fs_free_blocks(&fs)==FS_BLOCKS-2);
    assert(fs_delete(&fs,"report.txt")==0);
    assert(fs_delete(&fs,"report.txt")==-1);
    int replacement=fs_create(&fs,"new.txt");
    assert(replacement>=0 && fs.entries[replacement].block==first_block);
    printf("Learning 18: file create/delete and block reuse PASS\n");
    printf("Remaining free blocks: %u\n",fs_free_blocks(&fs));
    return 0;
}
