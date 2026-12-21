#ifndef LEARNING28_FAULT_FS_H
#define LEARNING28_FAULT_FS_H
#include <stddef.h>
#define FFS_CAPACITY 16
typedef struct { unsigned char used[FFS_CAPACITY]; unsigned count;
    int fail_after; } FaultFS;
void fault_init(FaultFS *fs);
void fault_fail_after(FaultFS *fs,int operations);
int fault_allocate(FaultFS *fs);
int fault_release(FaultFS *fs,int block);
int fault_check(const FaultFS *fs);
#endif
