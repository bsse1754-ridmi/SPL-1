#include "inode.h"
#include <stdio.h>

void inode_initialize(Inode *node, uint32_t number, InodeType type) {
    if (!node) return;
    node->number = number;
    node->type = type;
    node->link_count = (type == INODE_UNUSED) ? 0u : 1u;
    node->size_bytes = 0;
    for (size_t i = 0; i < INODE_DIRECT_SLOTS; ++i) node->direct[i] = INODE_INVALID_BLOCK;
}

int inode_attach_block(Inode *node, uint32_t logical_index, uint32_t disk_block) {
    if (!node || node->type == INODE_UNUSED || logical_index >= INODE_DIRECT_SLOTS ||
        disk_block == INODE_INVALID_BLOCK || node->direct[logical_index] != INODE_INVALID_BLOCK)
        return 0;
    for (size_t i = 0; i < INODE_DIRECT_SLOTS; ++i)
        if (node->direct[i] == disk_block) return 0;
    node->direct[logical_index] = disk_block;
    return 1;
}

int inode_resize(Inode *node, uint64_t new_size) {
    if (!node || node->type == INODE_UNUSED ||
        new_size > (uint64_t)INODE_DIRECT_SLOTS * INODE_BLOCK_BYTES) return 0;
    uint64_t required = (new_size + INODE_BLOCK_BYTES - 1u) / INODE_BLOCK_BYTES;
    for (uint64_t i = 0; i < required; ++i)
        if (node->direct[i] == INODE_INVALID_BLOCK) return 0;
    node->size_bytes = new_size;
    return 1;
}

int inode_validate(const Inode *node) {
    if (!node || node->type < INODE_UNUSED || node->type > INODE_DIRECTORY) return 0;
    if (node->type == INODE_UNUSED) return node->link_count == 0 && node->size_bytes == 0;
    if (node->link_count == 0 || node->size_bytes > (uint64_t)INODE_DIRECT_SLOTS * INODE_BLOCK_BYTES) return 0;
    uint64_t needed = (node->size_bytes + INODE_BLOCK_BYTES - 1u) / INODE_BLOCK_BYTES;
    for (size_t i = 0; i < INODE_DIRECT_SLOTS; ++i) {
        if (i < needed && node->direct[i] == INODE_INVALID_BLOCK) return 0;
        if (node->direct[i] == INODE_INVALID_BLOCK) continue;
        for (size_t j = i + 1; j < INODE_DIRECT_SLOTS; ++j)
            if (node->direct[i] == node->direct[j]) return 0;
    }
    return 1;
}

void inode_print(const Inode *node) {
    if (!node) return;
    printf("Inode #%u | type=%d | links=%u | size=%llu bytes\n",
           node->number, (int)node->type, node->link_count,
           (unsigned long long)node->size_bytes);
    for (size_t i = 0; i < INODE_DIRECT_SLOTS; ++i)
        if (node->direct[i] == INODE_INVALID_BLOCK) printf("  direct[%zu] = empty\n", i);
        else printf("  direct[%zu] = disk block %u\n", i, node->direct[i]);
}
