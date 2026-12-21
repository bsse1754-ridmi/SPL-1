#ifndef LEARNING25_MOUNT_H
#define LEARNING25_MOUNT_H
#include <stdint.h>
#define FS_MAGIC 0x53504c31u
#define FS_VERSION 1u
typedef struct { uint32_t magic,version,blocks,clean; } Superblock;
typedef struct { Superblock sb; int mounted; int read_only; } Mount;
void fs_format(Mount *m, uint32_t blocks);
int fs_mount(Mount *m, int read_only);
int fs_mark_write(Mount *m);
int fs_unmount(Mount *m);
#endif
