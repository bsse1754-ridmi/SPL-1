#ifndef LEARNING26_INTEGRATED_FS_H
#define LEARNING26_INTEGRATED_FS_H
#include <stddef.h>
#include <stdint.h>
#define IFS_FILES 12
#define IFS_BLOCKS 32
#define IFS_BLOCK_SIZE 64
typedef struct { char name[24]; int used; int block; size_t length; } IFSFile;
typedef struct { IFSFile files[IFS_FILES]; uint8_t used[IFS_BLOCKS];
    unsigned char blocks[IFS_BLOCKS][IFS_BLOCK_SIZE]; } IntegratedFS;
void ifs_init(IntegratedFS *fs);
int ifs_create(IntegratedFS *fs,const char *name);
int ifs_write(IntegratedFS *fs,const char *name,const char *text);
int ifs_read(const IntegratedFS *fs,const char *name,char *out,size_t cap);
int ifs_remove(IntegratedFS *fs,const char *name);
int ifs_verify(const IntegratedFS *fs);
#endif
