#ifndef LEARNING29_ALLOCATOR_BENCH_H
#define LEARNING29_ALLOCATOR_BENCH_H
#define BENCH_BLOCKS 2048
typedef struct { unsigned char used[BENCH_BLOCKS]; unsigned next_hint; } BenchAllocator;
void bench_init(BenchAllocator *a);
int bench_linear(BenchAllocator *a,unsigned long *probes);
int bench_hint(BenchAllocator *a,unsigned long *probes);
int bench_free(BenchAllocator *a,int index);
#endif
