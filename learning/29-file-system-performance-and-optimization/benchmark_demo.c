#include "allocator_bench.h"
#include <assert.h>
#include <stdio.h>
int main(void){
    BenchAllocator linear,hinted;bench_init(&linear);bench_init(&hinted);
    unsigned long p_linear=0,p_hint=0;
    for(int i=0;i<1000;i++){
        assert(bench_linear(&linear,&p_linear)>=0);
        assert(bench_hint(&hinted,&p_hint)>=0);
    }
    printf("Learning 29: 1000 allocations\nlinear probes: %lu\nhint probes: %lu\n",
           p_linear,p_hint);
    assert(p_hint<p_linear);
    assert(bench_free(&hinted,500)==0);
    assert(bench_free(&hinted,500)==-1);
    puts("Allocator benchmark and correctness PASS");return 0;
}
