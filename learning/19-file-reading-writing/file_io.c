#include "file_io.h"
#include <string.h>
void bytefile_init(ByteFile *file) {if(file) memset(file,0,sizeof(*file));}
int bytefile_write(ByteFile *file,size_t offset,const void *src,size_t count) {
    if(!file || (count && !src) || offset>FILE_CAPACITY || count>FILE_CAPACITY-offset) return -1;
    if(!count) return 0;
    if(offset>file->length) memset(file->bytes+file->length,0,offset-file->length);
    memcpy(file->bytes+offset,src,count);
    if(offset+count>file->length) file->length=offset+count;
    return 0;
}
size_t bytefile_read(const ByteFile *file,size_t offset,void *dst,size_t count) {
    if(!file || (count && !dst) || offset>=file->length) return 0;
    if(count>file->length-offset) count=file->length-offset;
    if(count) memcpy(dst,file->bytes+offset,count);
    return count;
}
int bytefile_truncate(ByteFile *file,size_t new_size) {
    if(!file || new_size>FILE_CAPACITY) return -1;
    if(new_size>file->length) memset(file->bytes+file->length,0,new_size-file->length);
    else if(new_size<file->length) memset(file->bytes+new_size,0,file->length-new_size);
    file->length=new_size;
    return 0;
}
