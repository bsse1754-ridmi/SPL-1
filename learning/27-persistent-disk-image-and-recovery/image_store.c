#include "image_store.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define MAGIC 0x534c3237u
#define VERSION 1u
static uint32_t hash_bytes(const unsigned char *p,size_t n){
    uint32_t h=2166136261u;
    for(size_t i=0;i<n;i++) {h^=p[i];h*=16777619u;}
    return h;
}
void image_init(ImageStore *s){if(s)memset(s,0,sizeof(*s));}
int image_put(ImageStore *s,const char *name,const char *value){
    if(!s || !name || !value || !*name || strlen(name)>=IMG_NAME ||
       strlen(value)>=IMG_DATA)return -1;
    int free_slot=-1;
    for(int i=0;i<IMG_SLOTS;i++){
        if(!strcmp(s->entries[i].name,name)){free_slot=i;break;}
        if(free_slot<0 && !s->entries[i].name[0])free_slot=i;
    }
    if(free_slot<0)return -1;
    ImageEntry *e=&s->entries[free_slot];memset(e,0,sizeof(*e));
    strcpy(e->name,name);strcpy(e->data,value);return 0;
}
const char *image_get(const ImageStore *s,const char *name){
    if(!s || !name)return NULL;
    for(int i=0;i<IMG_SLOTS;i++)if(!strcmp(s->entries[i].name,name))
        return s->entries[i].data;
    return NULL;
}
static int write_u32(FILE *fp,uint32_t n){
    unsigned char b[4]={(unsigned char)n,(unsigned char)(n>>8),
        (unsigned char)(n>>16),(unsigned char)(n>>24)};
    return fwrite(b,1,4,fp)==4?0:-1;
}
static int read_u32(FILE *fp,uint32_t *n){
    unsigned char b[4];if(fread(b,1,4,fp)!=4)return -1;
    *n=(uint32_t)b[0]|((uint32_t)b[1]<<8)|((uint32_t)b[2]<<16)|((uint32_t)b[3]<<24);
    return 0;
}
int image_save(const ImageStore *s,const char *path){
    if(!s || !path || strlen(path)>4000)return -1;
    char tmp[4096];int n=snprintf(tmp,sizeof(tmp),"%s.tmp",path);
    if(n<0 || (size_t)n>=sizeof(tmp))return -1;
    FILE *f=fopen(tmp,"wb");if(!f)return -1;
    uint32_t sum=hash_bytes((const unsigned char *)s->entries,sizeof(s->entries));
    int ok=write_u32(f,MAGIC)==0 && write_u32(f,VERSION)==0 &&
        write_u32(f,sum)==0 && fwrite(s->entries,1,sizeof(s->entries),f)==sizeof(s->entries);
    if(fclose(f)!=0)ok=0;
    if(!ok || rename(tmp,path)!=0){remove(tmp);return -1;}
    return 0;
}
int image_load(ImageStore *s,const char *path){
    if(!s || !path)return -1;
    FILE *f=fopen(path,"rb");if(!f)return -1;
    uint32_t magic=0,version=0,expected=0;ImageStore temp;
    int ok=read_u32(f,&magic)==0 && read_u32(f,&version)==0 &&
        read_u32(f,&expected)==0 && magic==MAGIC && version==VERSION &&
        fread(temp.entries,1,sizeof(temp.entries),f)==sizeof(temp.entries) &&
        fgetc(f)==EOF &&
        hash_bytes((const unsigned char *)temp.entries,sizeof(temp.entries))==expected;
    if(fclose(f)!=0)ok=0;
    if(!ok)return -1;
    for(int i=0;i<IMG_SLOTS;i++)if(!memchr(temp.entries[i].name,0,IMG_NAME) ||
        !memchr(temp.entries[i].data,0,IMG_DATA))return -1;
    *s=temp;return 0;
}
