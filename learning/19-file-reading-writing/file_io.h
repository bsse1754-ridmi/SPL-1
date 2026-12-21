#ifndef LEARNING19_FILE_IO_H
#define LEARNING19_FILE_IO_H
#include <stddef.h>
#define FILE_CAPACITY 96
typedef struct {unsigned char bytes[FILE_CAPACITY];size_t length;} ByteFile;
void bytefile_init(ByteFile *file);
int bytefile_write(ByteFile *file,size_t offset,const void *src,size_t count);
size_t bytefile_read(const ByteFile *file,size_t offset,void *dst,size_t count);
int bytefile_truncate(ByteFile *file,size_t new_size);
#endif
