#include "journal.h"
#include <string.h>
void disk_initialize(DiskImage *disk) { if(disk) memset(disk,0,sizeof(*disk)); }
void journal_initialize(Journal *journal) { if(journal) memset(journal,0,sizeof(*journal)); }
int journal_begin(Journal *journal,const DiskImage *disk,unsigned block,uint32_t value) {
    if(!journal || !disk || block>=JOURNAL_BLOCKS || journal->count>=JOURNAL_RECORDS) return -1;
    unsigned i=journal->count++;
    journal->records[i]=(JournalRecord){.block=block,.old_value=disk->blocks[block],
      .new_value=value,.valid=1,.committed=0};
    return (int)i;
}
int journal_commit(Journal *journal,unsigned record_index) {
    if(!journal || record_index>=journal->count || !journal->records[record_index].valid) return -1;
    journal->records[record_index].committed=1;
    return 0;
}
int journal_apply(Journal *journal,DiskImage *disk,unsigned record_index) {
    if(!journal || !disk || record_index>=journal->count) return -1;
    JournalRecord *rec=&journal->records[record_index];
    if(!rec->valid || !rec->committed || rec->block>=JOURNAL_BLOCKS) return -1;
    disk->blocks[rec->block]=rec->new_value;
    return 0;
}
int journal_recover(Journal *journal,DiskImage *disk) {
    if(!journal || !disk) return -1;
    /* This toy redo journal assumes records are replayed in commit order. */
    for(unsigned i=0;i<journal->count;i++) {
        JournalRecord *rec=&journal->records[i];
        if(!rec->valid || rec->block>=JOURNAL_BLOCKS) return -1;
        if(rec->committed) disk->blocks[rec->block]=rec->new_value;
    }
    return 0;
}
