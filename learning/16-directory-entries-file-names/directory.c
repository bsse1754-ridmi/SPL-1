#include "directory.h"
#include <stdio.h>
#include <string.h>
static int valid_name(const char *name) {
    if(!name) return 0;
    size_t n=strlen(name);
    return n>0 && n<=DIR_NAME_MAX && strcmp(name,".")!=0 &&
      strcmp(name,"..")!=0 && strchr(name,'/')==NULL;
}
static int find_index(const Directory *d,const char *name) {
    if(!d || !name) return -1;
    for(unsigned i=0;i<DIR_SLOTS;i++) if(d->entries[i].inode && strcmp(d->entries[i].name,name)==0) return (int)i;
    return -1;
}
void dir_init(Directory *d) {if(d) memset(d,0,sizeof(*d));}
int dir_add(Directory *d,const char *name,uint32_t inode) {
    if(!d || !valid_name(name) || !inode || find_index(d,name)>=0) return 0;
    for(unsigned i=0;i<DIR_SLOTS;i++) if(!d->entries[i].inode) {
        d->entries[i].inode=inode; strcpy(d->entries[i].name,name); return 1;
    }
    return 0;
}
int dir_lookup(const Directory *d,const char *name,uint32_t *inode) {
    if(!inode) return 0;
    int index=find_index(d,name); if(index<0) return 0;
    *inode=d->entries[index].inode; return 1;
}
int dir_rename(Directory *d,const char *oldname,const char *newname) {
    if(!d || !valid_name(newname)) return 0;
    int index=find_index(d,oldname);
    if(index<0 || find_index(d,newname)>=0) return 0;
    strcpy(d->entries[index].name,newname); return 1;
}
int dir_remove(Directory *d,const char *name) {
    int index=find_index(d,name); if(index<0) return 0;
    memset(&d->entries[index],0,sizeof(d->entries[index])); return 1;
}
static int put_u32(FILE *f,uint32_t v) {
    unsigned char b[4]={(unsigned char)v,(unsigned char)(v>>8),
      (unsigned char)(v>>16),(unsigned char)(v>>24)};
    return fwrite(b,1,4,f)==4;
}
static int get_u32(FILE *f,uint32_t *v) {
    unsigned char b[4]; if(fread(b,1,4,f)!=4) return 0;
    *v=(uint32_t)b[0]|((uint32_t)b[1]<<8)|((uint32_t)b[2]<<16)|((uint32_t)b[3]<<24); return 1;
}
int dir_save(const Directory *d,const char *path) {
    if(!d || !path) return 0;
    FILE *f=fopen(path,"wb"); if(!f) return 0;
    int ok=fwrite("DENT",1,4,f)==4 && put_u32(f,1);
    for(unsigned i=0;i<DIR_SLOTS && ok;i++) {
        ok=put_u32(f,d->entries[i].inode) &&
          fwrite(d->entries[i].name,1,sizeof(d->entries[i].name),f)==sizeof(d->entries[i].name);
    }
    if(fclose(f)!=0) ok=0;
    return ok;
}
int dir_load(Directory *d,const char *path) {
    if(!d || !path) return 0;
    FILE *f=fopen(path,"rb"); if(!f) return 0;
    Directory tmp; dir_init(&tmp);
    unsigned char magic[4]; uint32_t version;
    int ok=fread(magic,1,4,f)==4 && memcmp(magic,"DENT",4)==0 &&
        get_u32(f,&version) && version==1;
    for(unsigned i=0;i<DIR_SLOTS && ok;i++) {
        DirEntry *e=&tmp.entries[i];
        ok=get_u32(f,&e->inode) && fread(e->name,1,sizeof(e->name),f)==sizeof(e->name);
        if(ok && (!memchr(e->name,'\0',sizeof(e->name)) ||
            (e->inode ? !valid_name(e->name) : e->name[0]!=0))) ok=0;
        if(ok && e->inode) for(unsigned j=0;j<i;j++)
            if(tmp.entries[j].inode && strcmp(tmp.entries[j].name,e->name)==0) ok=0;
    }
    if(ok && fgetc(f)!=EOF) ok=0;
    if(ferror(f)) ok=0;
    if(fclose(f)!=0) ok=0;
    if(ok) *d=tmp;
    return ok;
}
