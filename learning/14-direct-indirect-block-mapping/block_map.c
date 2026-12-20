#include "block_map.h"
#include <stddef.h>

void disk_init(SimDisk *disk) {
    if (!disk) return;
    for (uint32_t i = 0; i < MAP_DISK_BLOCKS; ++i)
        disk->allocated[i] = (i < MAP_RESERVED) ? 1u : 0u;
}
void map_init(BlockMap *map) {
    if (!map) return;
    for (size_t i = 0; i < MAP_DIRECT; ++i) map->direct[i] = MAP_NONE;
    map->indirect_block = MAP_NONE;
    for (size_t i = 0; i < MAP_INDIRECT; ++i) map->indirect_entries[i] = MAP_NONE;
}
static uint32_t find_free(const SimDisk *disk) {
    for (uint32_t i = MAP_RESERVED; i < MAP_DISK_BLOCKS; ++i)
        if (!disk->allocated[i]) return i;
    return MAP_NONE;
}
int map_get(const BlockMap *map, uint32_t logical, uint32_t *physical) {
    if (!map || !physical || logical >= MAP_MAX_LOGICAL) return 0;
    uint32_t value = (logical < MAP_DIRECT)
                   ? map->direct[logical]
                   : map->indirect_entries[logical - MAP_DIRECT];
    if (value == MAP_NONE) return 0;
    *physical = value;
    return 1;
}
int map_allocate(BlockMap *map, SimDisk *disk, uint32_t logical) {
    if (!map || !disk || logical >= MAP_MAX_LOGICAL) return 0;
    uint32_t unused;
    if (map_get(map, logical, &unused)) return 0;
    if (logical >= MAP_DIRECT && map->indirect_block == MAP_NONE) {
        // Allocate the indirect index block and the first data block atomically.
        uint32_t index = find_free(disk);
        if (index == MAP_NONE) return 0;
        disk->allocated[index] = 1;
        uint32_t data = find_free(disk);
        if (data == MAP_NONE) {
            disk->allocated[index] = 0;
            return 0;
        }
        disk->allocated[data] = 1;
        map->indirect_block = index;
        map->indirect_entries[logical - MAP_DIRECT] = data;
        return 1;
    }
    uint32_t data = find_free(disk);
    if (data == MAP_NONE) return 0;
    disk->allocated[data] = 1;
    if (logical < MAP_DIRECT) map->direct[logical] = data;
    else map->indirect_entries[logical - MAP_DIRECT] = data;
    return 1;
}
unsigned disk_used(const SimDisk *disk) {
    if (!disk) return 0;
    unsigned count = 0;
    for (size_t i = 0; i < MAP_DISK_BLOCKS; ++i) count += disk->allocated[i] != 0;
    return count;
}
