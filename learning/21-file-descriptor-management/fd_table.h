#ifndef LEARNING21_FD_TABLE_H
#define LEARNING21_FD_TABLE_H
#include <stddef.h>
#include <stdint.h>
#define FD_MAX_FILES 8
#define FD_MAX_OPEN 12
#define FD_DATA_CAP 128
#define FD_READ 1u
#define FD_WRITE 2u
typedef struct { char name[32]; unsigned char bytes[FD_DATA_CAP]; size_t size; int used; } VirtualFile;
typedef struct { int file_index; size_t offset; unsigned mode; unsigned references; int used; } OpenFile;
typedef struct { int open_index; int used; } Descriptor;
typedef struct { VirtualFile files[FD_MAX_FILES]; OpenFile opens[FD_MAX_OPEN]; Descriptor descriptors[FD_MAX_OPEN]; } FdSystem;
void fd_init(FdSystem *fs);
int fd_create(FdSystem *fs, const char *name);
int fd_open(FdSystem *fs, const char *name, unsigned mode);
int fd_dup(FdSystem *fs, int fd);
int fd_seek(FdSystem *fs, int fd, size_t offset);
int fd_read(FdSystem *fs, int fd, void *out, size_t length);
int fd_write(FdSystem *fs, int fd, const void *in, size_t length);
int fd_close(FdSystem *fs, int fd);
#endif
