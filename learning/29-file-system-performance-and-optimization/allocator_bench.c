#include "allocator_bench.h"
#include <string.h>
void bench_init(BenchAllocator *a){if(a)memset(a,0,sizeof(*a));}
int bench_linear(BenchAllocator *a,unsigned long *probes){
    if(!a || !probes)return -1;
    for(int i=0;i<BENCH_BLOCKS;i++){
        ++*probes;
        if(!a->used[i]){a->used[i]=1;return i;}
    }
    return -1;
}
int bench_hint(BenchAllocator *a,unsigned long *probes){
    if(!a || !probes)return -1;
    for(unsigned i=0;i<BENCH_BLOCKS;i++){
        unsigned at=(a->next_hint+i)%BENCH_BLOCKS;
        ++*probes;
        if(!a->used[at]){a->used[at]=1;
            a->next_hint=(at+1)%BENCH_BLOCKS;return (int)at;}
    }
    return -1;
}
int bench_free(BenchAllocator *a,int index){
    if(!a || index<0 || index>=BENCH_BLOCKS || !a->used[index])return -1;
    a->used[index]=0;return 0;
}
