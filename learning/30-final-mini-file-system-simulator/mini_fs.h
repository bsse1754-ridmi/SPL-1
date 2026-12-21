#ifndef LEARNING30_MINI_FS_H
#define LEARNING30_MINI_FS_H
#include <stddef.h>
#define MINI_FILES 16
#define MINI_NAME 32
#define MINI_BYTES 128
typedef struct {char name[MINI_NAME];char contents[MINI_BYTES];int used;} MiniFile;
typedef struct {MiniFile files[MINI_FILES];} MiniFS;
void mini_format(MiniFS *fs);
int mini_touch(MiniFS *fs,const char *name);
int mini_write(MiniFS *fs,const char *name,const char *data);
const char *mini_cat(const MiniFS *fs,const char *name);
int mini_rm(MiniFS *fs,const char *name);
void mini_ls(const MiniFS *fs);
int mini_save(const MiniFS *fs,const char *path);
int mini_load(MiniFS *fs,const char *path);
#endif
