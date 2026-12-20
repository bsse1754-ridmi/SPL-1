#ifndef LEARNING15_INODE_TABLE_H
#define LEARNING15_INODE_TABLE_H
#include <stdint.h>
#define INODE_SLOTS 16u
#define INODE_NAME_MAX 31u
#define INODE_PATH "learning15_inodes.bin"
typedef struct {
    uint32_t number, type, size, links;
    char name[INODE_NAME_MAX + 1];
} InodeRecord;
typedef struct { InodeRecord records[INODE_SLOTS]; } InodeTable;
void inode_table_init(InodeTable *table);
int inode_table_create(InodeTable *table, uint32_t type, const char *name, uint32_t *number);
const InodeRecord *inode_table_get(const InodeTable *table, uint32_t number);
int inode_table_resize(InodeTable *table, uint32_t number, uint32_t size);
int inode_table_remove(InodeTable *table, uint32_t number);
int inode_table_save(const InodeTable *table, const char *path);
int inode_table_load(InodeTable *table, const char *path);
#endif
