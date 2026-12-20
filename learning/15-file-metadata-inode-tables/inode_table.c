#include "inode_table.h"
#include <stdio.h>
#include <string.h>

/* Fixed, explicitly serialized educational format: magic + version + 16 records.
   No raw-struct fwrite: disk layout is independent of compiler padding. */
static int write_u32(FILE *f, uint32_t v) {
    unsigned char b[4]={(unsigned char)v,(unsigned char)(v>>8),
      (unsigned char)(v>>16),(unsigned char)(v>>24)};
    return fwrite(b,1,4,f)==4;
}
static int read_u32(FILE *f,uint32_t *v) {
    unsigned char b[4];
    if(fread(b,1,4,f)!=4) return 0;
    *v=(uint32_t)b[0]|((uint32_t)b[1]<<8)|((uint32_t)b[2]<<16)|((uint32_t)b[3]<<24);
    return 1;
}
void inode_table_init(InodeTable *t) { if(t) memset(t,0,sizeof(*t)); }
int inode_table_create(InodeTable *t,uint32_t type,const char *name,uint32_t *number) {
    if(!t || !name || !number || (type!=1 && type!=2)) return 0;
    size_t len=strlen(name);
    if(len==0 || len>INODE_NAME_MAX || strchr(name,'/')) return 0;
    for(uint32_t i=1;i<INODE_SLOTS;i++) {
        if(t->records[i].type && strcmp(t->records[i].name,name)==0) return 0;
    }
    for(uint32_t i=1;i<INODE_SLOTS;i++) if(t->records[i].type==0) {
        InodeRecord *r=&t->records[i];
        r->number=i; r->type=type; r->size=0; r->links=1;
        memcpy(r->name,name,len+1); *number=i; return 1;
    }
    return 0;
}
const InodeRecord *inode_table_get(const InodeTable *t,uint32_t n) {
    if(!t || n>=INODE_SLOTS || !t->records[n].type) return NULL;
    return &t->records[n];
}
int inode_table_resize(InodeTable *t,uint32_t n,uint32_t size) {
    if(!t || n>=INODE_SLOTS || t->records[n].type!=1) return 0;
    t->records[n].size=size; return 1;
}
int inode_table_remove(InodeTable *t,uint32_t n) {
    if(!t || n==0 || n>=INODE_SLOTS || !t->records[n].type) return 0;
    memset(&t->records[n],0,sizeof(t->records[n])); return 1;
}
int inode_table_save(const InodeTable *t,const char *path) {
    if(!t || !path) return 0;
    FILE *f=fopen(path,"wb"); if(!f) return 0;
    int ok=fwrite("INTB",1,4,f)==4 && write_u32(f,1);
    for(uint32_t i=0;i<INODE_SLOTS && ok;i++) {
        const InodeRecord *r=&t->records[i];
        ok=write_u32(f,r->number)&&write_u32(f,r->type)&&
            write_u32(f,r->size)&&write_u32(f,r->links)&&
            fwrite(r->name,1,sizeof(r->name),f)==sizeof(r->name);
    }
    if(fclose(f)!=0) ok=0;
    return ok;
}
int inode_table_load(InodeTable *t,const char *path) {
    if(!t || !path) return 0;
    FILE *f=fopen(path,"rb"); if(!f) return 0;
    InodeTable tmp; inode_table_init(&tmp);
    unsigned char magic[4]; uint32_t version;
    int ok=fread(magic,1,4,f)==4 && memcmp(magic,"INTB",4)==0 &&
           read_u32(f,&version) && version==1;
    for(uint32_t i=0;i<INODE_SLOTS && ok;i++) {
        InodeRecord *r=&tmp.records[i];
        ok=read_u32(f,&r->number)&&read_u32(f,&r->type)&&
           read_u32(f,&r->size)&&read_u32(f,&r->links)&&
           fread(r->name,1,sizeof(r->name),f)==sizeof(r->name);
        if(ok) {
            if(!memchr(r->name,'\0',sizeof(r->name))) ok=0;
            else if(r->type) {
                if(i==0 || r->number!=i || (r->type!=1 && r->type!=2) || r->links==0 || r->name[0]=='\0') ok=0;
            } else if(r->number || r->size || r->links || r->name[0]) ok=0;
        }
    }
    if(ok && fgetc(f)!=EOF) ok=0;
    if(ferror(f)) ok=0;
    if(fclose(f)!=0) ok=0;
    if(ok) *t=tmp;
    return ok;
}
