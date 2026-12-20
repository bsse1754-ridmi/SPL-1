#include "inode.h"
#include <stdio.h>
#include <stdlib.h>

static void require(int condition, const char *message) {
    printf("%s: %s\n", message, condition ? "PASS" : "FAIL");
    if (!condition) exit(EXIT_FAILURE);
}
int main(void) {
    Inode file;
    inode_initialize(&file, 7u, INODE_FILE);
    require(inode_validate(&file), "New inode valid");
    require(inode_attach_block(&file, 0u, 30u), "Attach first block");
    require(inode_attach_block(&file, 1u, 31u), "Attach second block");
    require(!inode_attach_block(&file, 2u, 31u), "Duplicate physical block rejected");
    require(inode_resize(&file, 700u), "Resize file to 700 bytes");
    require(!inode_resize(&file, 1600u), "Resize without required blocks rejected");
    require(inode_validate(&file), "Final metadata valid");
    inode_print(&file);
    return 0;
}
