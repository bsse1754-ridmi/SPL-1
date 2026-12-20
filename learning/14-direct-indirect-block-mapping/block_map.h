#ifndef LEARNING14_BLOCK_MAP_H
#define LEARNING14_BLOCK_MAP_H
#include <stdint.h>

#define MAP_DIRECT 4u
#define MAP_INDIRECT 8u
#define MAP_MAX_LOGICAL (MAP_DIRECT + MAP_INDIRECT)
#define MAP_DISK_BLOCKS 64u
#define MAP_RESERVED 8u
#define MAP_NONE UINT32_MAX

typedef struct {
    uint32_t direct[MAP_DIRECT];
    uint32_t indirect_block;
    uint32_t indirect_entries[MAP_INDIRECT];
} BlockMap;

typedef struct {
    unsigned char allocated[MAP_DISK_BLOCKS];
} SimDisk;

void disk_init(SimDisk *disk);
void map_init(BlockMap *map);
int map_get(const BlockMap *map, uint32_t logical, uint32_t *physical);
int map_allocate(BlockMap *map, SimDisk *disk, uint32_t logical);
unsigned disk_used(const SimDisk *disk);
#endif
