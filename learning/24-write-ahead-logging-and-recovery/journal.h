#ifndef LEARNING24_JOURNAL_H
#define LEARNING24_JOURNAL_H
#include <stdint.h>
#define JOURNAL_BLOCKS 8
#define JOURNAL_RECORDS 16
typedef struct { uint32_t blocks[JOURNAL_BLOCKS]; } DiskImage;
typedef struct { unsigned block; uint32_t old_value,new_value; int valid,committed; } JournalRecord;
typedef struct { JournalRecord records[JOURNAL_RECORDS]; unsigned count; } Journal;
void disk_initialize(DiskImage *disk);
void journal_initialize(Journal *journal);
/* Log old/new values, but do not update the disk yet. */
int journal_begin(Journal *journal,const DiskImage *disk,unsigned block,uint32_t value);
int journal_commit(Journal *journal,unsigned record_index);
int journal_apply(Journal *journal,DiskImage *disk,unsigned record_index);
/* Redo committed operations and ignore uncommitted records. */
int journal_recover(Journal *journal,DiskImage *disk);
#endif
