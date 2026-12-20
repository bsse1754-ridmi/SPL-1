#ifndef LEARNING13_INODE_H
#define LEARNING13_INODE_H
#include <stdint.h>
#include <stddef.h>

#define INODE_DIRECT_SLOTS 4u
#define INODE_BLOCK_BYTES 512u
#define INODE_INVALID_BLOCK UINT32_MAX

typedef enum { INODE_UNUSED=0, INODE_FILE=1, INODE_DIRECTORY=2 } InodeType;
typedef struct {
    uint32_t number;
    InodeType type;
    uint32_t link_count;
    uint64_t size_bytes;
    uint32_t direct[INODE_DIRECT_SLOTS];
} Inode;

void inode_initialize(Inode *node, uint32_t number, InodeType type);
int inode_attach_block(Inode *node, uint32_t logical_index, uint32_t disk_block);
int inode_resize(Inode *node, uint64_t new_size);
int inode_validate(const Inode *node);
void inode_print(const Inode *node);
#endif
