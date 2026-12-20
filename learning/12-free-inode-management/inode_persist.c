#include "inode_bitmap.h"
#include <stdio.h>
#include <string.h>
#define STORE_FILE "learning12_inodes.bin"
int main(int argc, char **argv) {
    InodeBitmap map;
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <init|show|allocate|release|test>\n", argv[0]);
        return 1;
    }
    if (strcmp(argv[1], "init") == 0) {
        inode_bitmap_init(&map);
        if (!inode_bitmap_save(&map, STORE_FILE)) return 1;
        printf("Initialized %s: %u free inodes\n", STORE_FILE, inode_bitmap_free_count(&map));
        return 0;
    }
    if (!inode_bitmap_load(&map, STORE_FILE)) {
        fprintf(stderr, "Cannot load validated inode bitmap. Run init first.\n");
        return 1;
    }
    if (strcmp(argv[1], "show") == 0) {
        printf("Reserved: %u | Allocated: %u | Free: %u\n",
               RESERVED_INODES, map.allocated, inode_bitmap_free_count(&map));
        return 0;
    }
    if (strcmp(argv[1], "allocate") == 0) {
        int inode = inode_bitmap_allocate(&map);
        if (inode < 0 || !inode_bitmap_save(&map, STORE_FILE)) return 1;
        printf("Allocated inode: %d\n", inode);
        return 0;
    }
    if (strcmp(argv[1], "release") == 0) {
        int inode = -1;
        for (unsigned i = RESERVED_INODES; i < INODE_COUNT; ++i)
            if (inode_bitmap_test(&map, i) == 1) { inode = (int)i; break; }
        if (inode < 0 || inode_bitmap_release(&map, (unsigned)inode) != 1 ||
            !inode_bitmap_save(&map, STORE_FILE)) return 1;
        printf("Released inode: %d\n", inode);
        return 0;
    }
    if (strcmp(argv[1], "test") == 0) {
        printf("Persisted bitmap validation: %s\n", inode_bitmap_validate(&map) ? "PASS" : "FAIL");
        return inode_bitmap_validate(&map) ? 0 : 1;
    }
    fprintf(stderr, "Unknown command\n");
    return 1;
}
