#include "integrated_fs.h"
#include <string.h>
static int locate(const IntegratedFS *fs,const char *name) {
    if (!fs || !name) return -1;
    for (int i=0;i<IFS_FILES;i++)
        if (fs->files[i].used && strcmp(fs->files[i].name,name)==0) return i;
    return -1;
}
void ifs_init(IntegratedFS *fs) { if (fs) memset(fs,0,sizeof(*fs)); }
int ifs_create(IntegratedFS *fs,const char *name) {
    if (!fs || !name || !*name || strlen(name)>=sizeof(fs->files[0].name) ||
        strchr(name,'/') || locate(fs,name)>=0) return -1;
    int slot=-1,block=-1;
    for(int i=0;i<IFS_FILES;i++) if(!fs->files[i].used){slot=i;break;}
    for(int i=0;i<IFS_BLOCKS;i++) if(!fs->used[i]){block=i;break;}
    if(slot<0 || block<0) return -1;
    fs->used[block]=1;
    fs->files[slot].used=1; fs->files[slot].block=block;
    fs->files[slot].length=0; strcpy(fs->files[slot].name,name);
    memset(fs->blocks[block],0,IFS_BLOCK_SIZE); return 0;
}
int ifs_write(IntegratedFS *fs,const char *name,const char *text) {
    int i=locate(fs,name);
    if(i<0 || !text || strlen(text)>=IFS_BLOCK_SIZE) return -1;
    int b=fs->files[i].block; size_t n=strlen(text);
    memset(fs->blocks[b],0,IFS_BLOCK_SIZE);
    memcpy(fs->blocks[b],text,n); fs->files[i].length=n; return 0;
}
int ifs_read(const IntegratedFS *fs,const char *name,char *out,size_t cap) {
    int i=locate(fs,name);
    if(i<0 || !out || cap<=fs->files[i].length) return -1;
    memcpy(out,fs->blocks[fs->files[i].block],fs->files[i].length);
    out[fs->files[i].length]='\0'; return 0;
}
int ifs_remove(IntegratedFS *fs,const char *name) {
    int i=locate(fs,name); if(i<0) return -1;
    int b=fs->files[i].block; fs->used[b]=0;
    memset(fs->blocks[b],0,IFS_BLOCK_SIZE);
    memset(&fs->files[i],0,sizeof(fs->files[i])); return 0;
}
int ifs_verify(const IntegratedFS *fs) {
    if(!fs)return -1;
    unsigned char seen[IFS_BLOCKS]={0};
    for(int i=0;i<IFS_FILES;i++)if(fs->files[i].used){
        const IFSFile *f=&fs->files[i];
        if(f->block<0 || f->block>=IFS_BLOCKS || !fs->used[f->block] ||
           seen[f->block] || f->length>=IFS_BLOCK_SIZE ||
           !memchr(f->name,0,sizeof(f->name)))return -1;
        seen[f->block]=1;
        for(int j=i+1;j<IFS_FILES;j++)if(fs->files[j].used &&
            strcmp(f->name,fs->files[j].name)==0)return -1;
    }
    for(int b=0;b<IFS_BLOCKS;b++)if(fs->used[b]!=seen[b])return -1;
    return 0;
}
