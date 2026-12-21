#include "file_io.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void) {
    ByteFile f; bytefile_init(&f);
    assert(bytefile_write(&f,0,"hello",5)==0);
    assert(bytefile_write(&f,5," world",6)==0);
    char buf[32]={0};
    assert(bytefile_read(&f,0,buf,sizeof(buf))==11);
    assert(strcmp(buf,"hello world")==0);
    assert(bytefile_write(&f,6,"WORLD",5)==0);
    memset(buf,0,sizeof(buf));
    assert(bytefile_read(&f,0,buf,sizeof(buf))==11 && strcmp(buf,"hello WORLD")==0);
    assert(bytefile_write(&f,15,"!",1)==0);
    unsigned char gap[4]={1,1,1,1};
    assert(bytefile_read(&f,11,gap,4)==4);
    for(size_t i=0;i<4;++i) assert(gap[i]==0);
    assert(bytefile_write(&f,95,"xx",2)==-1);
    assert(bytefile_truncate(&f,5)==0 && f.length==5);
    assert(bytefile_truncate(&f,8)==0 && f.bytes[5]==0);
    puts("Learning 19: read, append, overwrite, sparse gap and truncate PASS");
    return 0;
}
