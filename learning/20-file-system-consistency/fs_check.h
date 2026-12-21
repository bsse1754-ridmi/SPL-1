#ifndef LEARNING20_FS_CHECK_H
#define LEARNING20_FS_CHECK_H
#define CHECK_BLOCKS 32
#define CHECK_INODES 12
#define CHECK_DIRECT 3
typedef struct {int used; int size; int blocks[CHECK_DIRECT];} CheckInode;
typedef struct {unsigned char bitmap[CHECK_BLOCKS];CheckInode inodes[CHECK_INODES];} CheckFS;
typedef struct {int missing_bitmap_bits;int orphan_bitmap_bits;int duplicate_references;int invalid_pointers;int invalid_sizes;} CheckReport;
void checkfs_init(CheckFS *fs);
CheckReport checkfs_scan(const CheckFS *fs);
int checkfs_ok(CheckReport report);
#endif
