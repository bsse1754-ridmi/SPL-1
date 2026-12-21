#include "mount.h"
#include <assert.h>
#include <stdio.h>
int main(void) {
    Mount m={0}; fs_format(&m,128);
    assert(fs_mount(&m,0)==0);
    assert(fs_mount(&m,0)==-1);
    assert(fs_mark_write(&m)==0 && m.sb.clean==0);
    assert(fs_unmount(&m)==0 && m.sb.clean==1);
    assert(fs_mount(&m,1)==0);
    assert(fs_mark_write(&m)==-1);
    assert(fs_unmount(&m)==0);
    m.sb.magic=0; assert(fs_mount(&m,0)==-1);
    puts("Learning 25: mount/unmount checks PASS"); return 0;
}
