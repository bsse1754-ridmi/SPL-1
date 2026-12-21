#include "file_lifecycle.h"
#include <string.h>
void fs_init(MiniFS *fs) { if (fs) memset(fs,0,sizeof(*fs)); }
static int valid_name(const char *name) {
    if (!name) return 0;
    size_t n=strlen(name);
    if (n==0 || n>=FS_FILENAME || !strcmp(name,".") || !strcmp(name,"..")) return 0;
    for (size_t i=0;i<n;++i) if(name[i]=='/' || (unsigned char)name[i]<32) return 0;
    return 1;
}
int fs_find(const MiniFS *fs,const char *name) {
    if(!fs || !name) return -1;
    for(int i=0;i<FS_SLOTS;++i) if(fs->entries[i].in_use && strcmp(fs->entries[i].name,name)==0) return i;
    return -1;
}
unsigned fs_free_blocks(const MiniFS *fs) {
    if(!fs) return 0;
    unsigned count=0;
    for(int i=0;i<FS_BLOCKS;++i) if(!fs->bitmap[i]) ++count;
    return count;
}
int fs_create(MiniFS *fs,const char *name) {
    if(!fs || !valid_name(name) || fs_find(fs,name)>=0) return -1;
    int slot=-1,block=-1;
    for(int i=0;i<FS_SLOTS;++i) if(!fs->entries[i].in_use) {slot=i;break;}
    for(int i=0;i<FS_BLOCKS;++i) if(!fs->bitmap[i]) {block=i;break;}
    if(slot<0 || block<0) return -1;
    FileEntry *e=&fs->entries[slot];
    strcpy(e->name,name); e->in_use=1; e->block=block; e->size=0;
    fs->bitmap[block]=1;
    return slot;
}
int fs_delete(MiniFS *fs,const char *name) {
    int slot=fs_find(fs,name);
    if(slot<0) return -1;
    int block=fs->entries[slot].block;
    if(block<0 || block>=FS_BLOCKS || !fs->bitmap[block]) return -1;
    fs->bitmap[block]=0;
    memset(&fs->entries[slot],0,sizeof(fs->entries[slot]));
    return 0;
}
