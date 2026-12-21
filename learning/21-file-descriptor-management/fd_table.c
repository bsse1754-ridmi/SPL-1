#include "fd_table.h"
#include <string.h>
#include <limits.h>
void fd_init(FdSystem *fs) { if (fs) memset(fs,0,sizeof(*fs)); }
static int file_by_name(const FdSystem *fs,const char *name) {
    for(int i=0;i<FD_MAX_FILES;i++) if(fs->files[i].used && strcmp(fs->files[i].name,name)==0) return i;
    return -1;
}
int fd_create(FdSystem *fs,const char *name) {
    if(!fs || !name || !*name || strlen(name)>=sizeof(fs->files[0].name) || file_by_name(fs,name)>=0) return -1;
    for(int i=0;i<FD_MAX_FILES;i++) if(!fs->files[i].used) {
        fs->files[i].used=1;
        strcpy(fs->files[i].name,name);
        return i;
    }
    return -1;
}
static int valid_fd(FdSystem *fs,int fd) {
    return fs && fd>=0 && fd<FD_MAX_OPEN && fs->descriptors[fd].used &&
      fs->descriptors[fd].open_index>=0 && fs->descriptors[fd].open_index<FD_MAX_OPEN &&
      fs->opens[fs->descriptors[fd].open_index].used;
}
int fd_open(FdSystem *fs,const char *name,unsigned mode) {
    if(!fs || !name || (mode & ~(FD_READ|FD_WRITE)) || !(mode&(FD_READ|FD_WRITE))) return -1;
    int file=file_by_name(fs,name),oi=-1,di=-1;
    if(file<0) return -1;
    for(int i=0;i<FD_MAX_OPEN;i++) {
        if(!fs->opens[i].used && oi<0) oi=i;
        if(!fs->descriptors[i].used && di<0) di=i;
    }
    if(oi<0 || di<0) return -1;
    fs->opens[oi]=(OpenFile){.file_index=file,.offset=0,.mode=mode,.references=1,.used=1};
    fs->descriptors[di]=(Descriptor){.open_index=oi,.used=1};
    return di;
}
int fd_dup(FdSystem *fs,int fd) {
    if(!valid_fd(fs,fd)) return -1;
    int oi=fs->descriptors[fd].open_index;
    for(int i=0;i<FD_MAX_OPEN;i++) if(!fs->descriptors[i].used) {
        fs->descriptors[i]=(Descriptor){.open_index=oi,.used=1};
        fs->opens[oi].references++;
        return i;
    }
    return -1;
}
int fd_seek(FdSystem *fs,int fd,size_t offset) {
    if(!valid_fd(fs,fd) || offset>FD_DATA_CAP) return -1;
    fs->opens[fs->descriptors[fd].open_index].offset=offset;
    return 0;
}
int fd_read(FdSystem *fs,int fd,void *out,size_t length) {
    if(!valid_fd(fs,fd) || (!out && length) || length>INT_MAX) return -1;
    OpenFile *op=&fs->opens[fs->descriptors[fd].open_index];
    if(!(op->mode & FD_READ)) return -1;
    VirtualFile *file=&fs->files[op->file_index];
    if(op->offset>=file->size) return 0;
    if(length>file->size-op->offset) length=file->size-op->offset;
    memcpy(out,file->bytes+op->offset,length);
    op->offset+=length;
    return (int)length;
}
int fd_write(FdSystem *fs,int fd,const void *in,size_t length) {
    if(!valid_fd(fs,fd) || (!in && length) || length>INT_MAX) return -1;
    OpenFile *op=&fs->opens[fs->descriptors[fd].open_index];
    if(!(op->mode & FD_WRITE) || length>FD_DATA_CAP-op->offset) return -1;
    VirtualFile *file=&fs->files[op->file_index];
    if(op->offset>file->size) memset(file->bytes+file->size,0,op->offset-file->size);
    memcpy(file->bytes+op->offset,in,length);
    op->offset+=length;
    if(op->offset>file->size) file->size=op->offset;
    return (int)length;
}
int fd_close(FdSystem *fs,int fd) {
    if(!valid_fd(fs,fd)) return -1;
    int oi=fs->descriptors[fd].open_index;
    fs->descriptors[fd]=(Descriptor){0};
    if(--fs->opens[oi].references==0) fs->opens[oi]=(OpenFile){0};
    return 0;
}
