#include "image_store.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void){
    const char *file="learning27_test.img";
    ImageStore s,t;image_init(&s);image_init(&t);
    assert(image_put(&s,"file.txt","persisted data")==0);
    assert(image_save(&s,file)==0);
    assert(image_load(&t,file)==0);
    assert(strcmp(image_get(&t,"file.txt"),"persisted data")==0);
    FILE *f=fopen(file,"r+b");assert(f);
    assert(fseek(f,15,SEEK_SET)==0);assert(fputc('X',f)!=EOF);assert(fclose(f)==0);
    assert(image_load(&t,file)==-1);
    assert(strcmp(image_get(&t,"file.txt"),"persisted data")==0);
    assert(remove(file)==0);
    puts("Learning 27: persistence and corruption detection PASS");return 0;
}
