#ifndef LEARNING18_FILE_LIFECYCLE_H
#define LEARNING18_FILE_LIFECYCLE_H
#define FS_SLOTS 16
#define FS_FILENAME 32
#define FS_BLOCKS 64
typedef struct {char name[FS_FILENAME]; int in_use; int block; unsigned size;} FileEntry;
typedef struct {FileEntry entries[FS_SLOTS]; unsigned char bitmap[FS_BLOCKS];} MiniFS;
void fs_init(MiniFS *fs);
int fs_create(MiniFS *fs, const char *name);
int fs_delete(MiniFS *fs, const char *name);
int fs_find(const MiniFS *fs, const char *name);
unsigned fs_free_blocks(const MiniFS *fs);
#endif
