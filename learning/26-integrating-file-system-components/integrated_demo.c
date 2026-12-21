#include "integrated_fs.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void){
    IntegratedFS fs; char output[IFS_BLOCK_SIZE]; ifs_init(&fs);
    assert(ifs_create(&fs,"notes.txt")==0);
    assert(ifs_create(&fs,"notes.txt")==-1);
    assert(ifs_write(&fs,"notes.txt","inode + directory + bitmap")==0);
    assert(ifs_read(&fs,"notes.txt",output,sizeof(output))==0);
    assert(strcmp(output,"inode + directory + bitmap")==0);
    assert(ifs_verify(&fs)==0);
    assert(ifs_remove(&fs,"notes.txt")==0);
    assert(ifs_verify(&fs)==0);
    assert(ifs_create(&fs,"reused.txt")==0);
    puts("Learning 26: integrated operations PASS");return 0;
}
