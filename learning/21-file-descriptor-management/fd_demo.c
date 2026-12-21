#include "fd_table.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void) {
    FdSystem fs; char out[16]={0};
    fd_init(&fs);
    assert(fd_create(&fs,"notes.txt")>=0);
    assert(fd_create(&fs,"notes.txt")==-1);
    int a=fd_open(&fs,"notes.txt",FD_READ|FD_WRITE);
    assert(a>=0 && fd_write(&fs,a,"hello",5)==5);
    int b=fd_dup(&fs,a);
    assert(b>=0 && fd_seek(&fs,a,0)==0);
    assert(fd_read(&fs,b,out,5)==5 && strcmp(out,"hello")==0);
    assert(fd_read(&fs,a,out,5)==0); /* dup shares offset */
    int c=fd_open(&fs,"notes.txt",FD_READ);
    assert(c>=0 && fd_read(&fs,c,out,5)==5); /* separate open has own offset */
    assert(fd_write(&fs,c,"x",1)==-1);
    assert(fd_close(&fs,a)==0 && fd_close(&fs,b)==0 && fd_close(&fs,c)==0);
    assert(fd_read(&fs,b,out,1)==-1);
    puts("Learning 21 PASS: open, read, write, seek, dup, close, access modes");
    return 0;
}
