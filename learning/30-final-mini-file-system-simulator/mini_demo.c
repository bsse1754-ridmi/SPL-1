#include "mini_fs.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(int argc,char **argv){
    MiniFS fs;mini_format(&fs);
    if(argc>1 && strcmp(argv[1],"--interactive")==0){
        char line[256];puts("MiniFS commands: touch NAME, write NAME TEXT, cat NAME, ls, rm NAME, save PATH, load PATH, format, exit");
        while(fputs("minifs> ",stdout),fflush(stdout),fgets(line,sizeof(line),stdin)){
            line[strcspn(line,"\n")]=0;
            char *command=strtok(line," \t");if(!command)continue;
            char *arg=strtok(NULL," \t");int result=-1;
            if(!strcmp(command,"exit"))break;
            if(!strcmp(command,"format")){mini_format(&fs);puts("formatted");continue;}
            if(!strcmp(command,"ls")){mini_ls(&fs);continue;}
            if(!strcmp(command,"touch") && arg)result=mini_touch(&fs,arg);
            else if(!strcmp(command,"rm") && arg)result=mini_rm(&fs,arg);
            else if(!strcmp(command,"save") && arg)result=mini_save(&fs,arg);
            else if(!strcmp(command,"load") && arg)result=mini_load(&fs,arg);
            else if(!strcmp(command,"cat") && arg){
                const char *s=mini_cat(&fs,arg);
                if(s){puts(s);continue;}
            }else if(!strcmp(command,"write") && arg){
                char *value=strtok(NULL,"");
                if(value)result=mini_write(&fs,arg,value);
            }
            puts(result==0?"ok":"error");
        }
        return 0;
    }
    const char *path="learning30_test.img";
    assert(mini_touch(&fs,"hello.txt")==0);
    assert(mini_write(&fs,"hello.txt","hello from SPL-1")==0);
    assert(mini_save(&fs,path)==0);
    mini_format(&fs);
    assert(mini_cat(&fs,"hello.txt")==NULL);
    assert(mini_load(&fs,path)==0);
    assert(strcmp(mini_cat(&fs,"hello.txt"),"hello from SPL-1")==0);
    assert(mini_rm(&fs,"hello.txt")==0);
    assert(mini_cat(&fs,"hello.txt")==NULL);
    assert(remove(path)==0);
    puts("Learning 30: mini file system PASS");return 0;
}
