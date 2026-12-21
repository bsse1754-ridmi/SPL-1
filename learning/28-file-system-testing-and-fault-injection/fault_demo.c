#include "fault_fs.h"
#include <assert.h>
#include <stdio.h>
int main(void){
    FaultFS fs;fault_init(&fs);
    fault_fail_after(&fs,0);
    assert(fault_allocate(&fs)==-1 && fs.count==0);
    fault_fail_after(&fs,2);
    assert(fault_allocate(&fs)==0);
    assert(fault_allocate(&fs)==1);
    assert(fault_allocate(&fs)==-1);
    assert(fault_check(&fs)==0);
    fault_fail_after(&fs,0);
    assert(fault_release(&fs,0)==-1 && fault_check(&fs)==0);
    fault_fail_after(&fs,-1);
    assert(fault_release(&fs,0)==0 && fault_check(&fs)==0);
    fs.count++;
    assert(fault_check(&fs)==-1);
    puts("Learning 28: fault injection and invariants PASS");return 0;
}
