#include "journal.h"
#include <assert.h>
#include <stdio.h>
int main(void) {
    DiskImage disk;Journal journal;
    disk_initialize(&disk);journal_initialize(&journal);
    int a=journal_begin(&journal,&disk,3,42);
    assert(a>=0 && disk.blocks[3]==0);
    assert(journal_commit(&journal,(unsigned)a)==0);
    /* Simulated crash BEFORE applying committed change. */
    assert(journal_recover(&journal,&disk)==0 && disk.blocks[3]==42);
    assert(journal_recover(&journal,&disk)==0 && disk.blocks[3]==42); /* idempotent redo */
    int b=journal_begin(&journal,&disk,4,99);
    assert(b>=0);
    /* Simulated crash BEFORE commit: no data change. */
    assert(journal_recover(&journal,&disk)==0 && disk.blocks[4]==0);
    assert(journal_apply(&journal,&disk,(unsigned)b)==-1);
    assert(journal_commit(&journal,(unsigned)b)==0);
    assert(journal_apply(&journal,&disk,(unsigned)b)==0 && disk.blocks[4]==99);
    puts("Learning 24 PASS: log, commit, replay, ignore incomplete entries");
    return 0;
}
