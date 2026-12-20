#include "inode_bitmap.h"
#include <stdio.h>
int main(void) {
    InodeBitmap map;
    inode_bitmap_init(&map);
    printf("Inodes: %u | Reserved: %u | Free: %u\n",
           INODE_COUNT, RESERVED_INODES, inode_bitmap_free_count(&map));
    int a = inode_bitmap_allocate(&map);
    int b = inode_bitmap_allocate(&map);
    printf("First allocations: %d, %d\n", a, b);
    printf("Release inode %d: %d\n", a, inode_bitmap_release(&map, (unsigned)a));
    printf("Release reserved inode 0: %d\n", inode_bitmap_release(&map, 0));
    printf("Next allocation (reused): %d\n", inode_bitmap_allocate(&map));
    unsigned additional = 0;
    while (inode_bitmap_allocate(&map) >= 0) ++additional;
    printf("Further allocated inodes: %u\n", additional);
    printf("Allocate when full: %d\n", inode_bitmap_allocate(&map));
    printf("Free inodes: %u\n", inode_bitmap_free_count(&map));
    printf("Bitmap valid: %s\n", inode_bitmap_validate(&map) ? "PASS" : "FAIL");
    return inode_bitmap_validate(&map) && inode_bitmap_free_count(&map) == 0 ? 0 : 1;
}
