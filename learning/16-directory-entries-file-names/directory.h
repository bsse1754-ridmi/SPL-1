#ifndef LEARNING16_DIRECTORY_H
#define LEARNING16_DIRECTORY_H
#include <stdint.h>
#define DIR_SLOTS 16u
#define DIR_NAME_MAX 27u
#define DIR_PATH "learning16_directory.bin"
typedef struct { uint32_t inode; char name[DIR_NAME_MAX+1]; } DirEntry;
typedef struct { DirEntry entries[DIR_SLOTS]; } Directory;
void dir_init(Directory *d);
int dir_add(Directory *d,const char *name,uint32_t inode);
int dir_lookup(const Directory *d,const char *name,uint32_t *inode);
int dir_rename(Directory *d,const char *oldname,const char *newname);
int dir_remove(Directory *d,const char *name);
int dir_save(const Directory *d,const char *path);
int dir_load(Directory *d,const char *path);
#endif
