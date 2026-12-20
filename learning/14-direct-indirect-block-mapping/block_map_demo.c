#include "block_map.h"
#include <stdio.h>
#include <stdlib.h>

static void check(int ok, const char *text) {
    printf("%s: %s\n", text, ok ? "PASS" : "FAIL");
    if (!ok) exit(EXIT_FAILURE);
}
int main(void) {
    BlockMap map;
    SimDisk disk;
    map_init(&map);
    disk_init(&disk);
    for (uint32_t logical = 0; logical < MAP_MAX_LOGICAL; ++logical)
        check(map_allocate(&map, &disk, logical), "Map new file block");
    check(map.indirect_block != MAP_NONE, "Indirect index allocated");
    check(disk_used(&disk) == MAP_RESERVED + MAP_MAX_LOGICAL + 1u,
          "One indirect metadata block counted");
    check(!map_allocate(&map, &disk, 0), "Duplicate mapping rejected");
    check(!map_allocate(&map, &disk, MAP_MAX_LOGICAL), "Beyond maximum rejected");
    printf("\nLogical -> physical disk blocks:\n");
    for (uint32_t logical = 0; logical < MAP_MAX_LOGICAL; ++logical) {
        uint32_t physical = MAP_NONE;
        check(map_get(&map, logical, &physical), "Lookup");
        printf("  %2u -> %2u (%s)\n", logical, physical,
               logical < MAP_DIRECT ? "direct" : "indirect");
    }
    printf("Indirect index at physical block %u\n", map.indirect_block);
    printf("Allocated disk blocks including reserved: %u\n", disk_used(&disk));
    return 0;
}
