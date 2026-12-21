#include "fault_fs.h"
#include <string.h>
void fault_init(FaultFS *fs){if(fs){memset(fs,0,sizeof(*fs));fs->fail_after=-1;}}
void fault_fail_after(FaultFS *fs,int operations){if(fs)fs->fail_after=operations;}
static int should_fail(FaultFS *fs){
    if(fs->fail_after<0)return 0;
    if(fs->fail_after==0)return 1;
    --fs->fail_after;return 0;
}
int fault_allocate(FaultFS *fs){
    if(!fs || should_fail(fs))return -1;
    for(int i=0;i<FFS_CAPACITY;i++)if(!fs->used[i]){
        fs->used[i]=1;fs->count++;return i;
    }
    return -1;
}
int fault_release(FaultFS *fs,int block){
    if(!fs || block<0 || block>=FFS_CAPACITY || !fs->used[block] ||
       should_fail(fs))return -1;
    fs->used[block]=0;--fs->count;return 0;
}
int fault_check(const FaultFS *fs){
    if(!fs)return -1;
    unsigned count=0;
    for(int i=0;i<FFS_CAPACITY;i++){
        if(fs->used[i]>1)return -1;
        count+=fs->used[i];
    }
    return count==fs->count?0:-1;
}
