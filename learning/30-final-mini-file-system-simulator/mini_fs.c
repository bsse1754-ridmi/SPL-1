#include "mini_fs.h"
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#define MINI_MAGIC 0x4d465331u
static int locate(const MiniFS *fs,const char *name){
    if(!fs || !name)return -1;
    for(int i=0;i<MINI_FILES;i++)if(fs->files[i].used &&
        strcmp(fs->files[i].name,name)==0)return i;
    return -1;
}
void mini_format(MiniFS *fs){if(fs)memset(fs,0,sizeof(*fs));}
int mini_touch(MiniFS *fs,const char *name){
    if(!fs || !name || !*name || strlen(name)>=MINI_NAME ||
       strchr(name,'/') || locate(fs,name)>=0)return -1;
    for(int i=0;i<MINI_FILES;i++)if(!fs->files[i].used){
        memset(&fs->files[i],0,sizeof(fs->files[i]));
        fs->files[i].used=1;strcpy(fs->files[i].name,name);return 0;
    }
    return -1;
}
int mini_write(MiniFS *fs,const char *name,const char *data){
    int i=locate(fs,name);
    if(i<0 || !data || strlen(data)>=MINI_BYTES)return -1;
    memset(fs->files[i].contents,0,MINI_BYTES);
    strcpy(fs->files[i].contents,data);return 0;
}
const char *mini_cat(const MiniFS *fs,const char *name){
    int i=locate(fs,name);return i<0?NULL:fs->files[i].contents;
}
int mini_rm(MiniFS *fs,const char *name){
    int i=locate(fs,name);if(i<0)return -1;
    memset(&fs->files[i],0,sizeof(fs->files[i]));return 0;
}
void mini_ls(const MiniFS *fs){
    if(!fs)return;
    for(int i=0;i<MINI_FILES;i++)if(fs->files[i].used)puts(fs->files[i].name);
}
int mini_save(const MiniFS *fs,const char *path){
    if(!fs || !path)return -1;
    FILE *f=fopen(path,"wb");if(!f)return -1;
    const unsigned char magic[4]={ 'M','F','S','1' };
    int ok=fwrite(magic,1,4,f)==4 && fwrite(fs,1,sizeof(*fs),f)==sizeof(*fs);
    if(fclose(f)!=0)ok=0;
    return ok?0:-1;
}
int mini_load(MiniFS *fs,const char *path){
    if(!fs || !path)return -1;
    FILE *f=fopen(path,"rb");if(!f)return -1;
    unsigned char magic[4];MiniFS tmp;
    int ok=fread(magic,1,4,f)==4 && memcmp(magic,"MFS1",4)==0 &&
        fread(&tmp,1,sizeof(tmp),f)==sizeof(tmp) && fgetc(f)==EOF;
    if(fclose(f)!=0)ok=0;
    if(!ok)return -1;
    for(int i=0;i<MINI_FILES;i++){
        MiniFile *e=&tmp.files[i];
        if(e->used!=0 && e->used!=1)return -1;
        if(e->used && (!memchr(e->name,0,MINI_NAME) ||
            !*e->name || !memchr(e->contents,0,MINI_BYTES)))return -1;
        for(int j=i+1;j<MINI_FILES;j++)if(e->used && tmp.files[j].used &&
           strcmp(e->name,tmp.files[j].name)==0)return -1;
    }
    *fs=tmp;return 0;
}
