#include "inode_bitmap.h"
#include <stdio.h>
#include <string.h>

static unsigned bit_get(const InodeBitmap *m, unsigned n) {
    return (m->bits[n / 8u] >> (n % 8u)) & 1u;
}
static void bit_set(InodeBitmap *m, unsigned n) {
    m->bits[n / 8u] |= (uint8_t)(1u << (n % 8u));
}
static void bit_clear(InodeBitmap *m, unsigned n) {
    m->bits[n / 8u] &= (uint8_t)~(1u << (n % 8u));
}
void inode_bitmap_init(InodeBitmap *map) {
    if (!map) return;
    memset(map, 0, sizeof(*map));
    for (unsigned i = 0; i < RESERVED_INODES; ++i) bit_set(map, i);
    map->allocated = RESERVED_INODES;
}
int inode_bitmap_test(const InodeBitmap *map, unsigned inode) {
    if (!map || inode >= INODE_COUNT) return -1;
    return (int)bit_get(map, inode);
}
int inode_bitmap_allocate(InodeBitmap *map) {
    if (!map || !inode_bitmap_validate(map)) return -1;
    for (unsigned i = RESERVED_INODES; i < INODE_COUNT; ++i) {
        if (!bit_get(map, i)) {
            bit_set(map, i);
            ++map->allocated;
            return (int)i;
        }
    }
    return -1;
}
int inode_bitmap_release(InodeBitmap *map, unsigned inode) {
    if (!map || inode < RESERVED_INODES || inode >= INODE_COUNT ||
        !inode_bitmap_validate(map) || !bit_get(map, inode)) return -1;
    bit_clear(map, inode);
    --map->allocated;
    return 1;
}
unsigned inode_bitmap_free_count(const InodeBitmap *map) {
    if (!inode_bitmap_validate(map)) return 0;
    return INODE_COUNT - map->allocated;
}
int inode_bitmap_validate(const InodeBitmap *map) {
    if (!map) return 0;
    unsigned count = 0;
    for (unsigned i = 0; i < INODE_COUNT; ++i) count += bit_get(map, i);
    for (unsigned i = 0; i < RESERVED_INODES; ++i)
        if (!bit_get(map, i)) return 0;
    return count == map->allocated;
}
static uint32_t checksum(const uint8_t *data, size_t n) {
    uint32_t h = UINT32_C(2166136261);
    for (size_t i = 0; i < n; ++i) {
        h ^= data[i];
        h *= UINT32_C(16777619);
    }
    return h;
}
static int write_u32(FILE *f, uint32_t x) {
    uint8_t b[4] = {(uint8_t)x, (uint8_t)(x >> 8),
                    (uint8_t)(x >> 16), (uint8_t)(x >> 24)};
    return fwrite(b, 1, 4, f) == 4;
}
static int read_u32(FILE *f, uint32_t *x) {
    uint8_t b[4];
    if (fread(b, 1, 4, f) != 4) return 0;
    *x = (uint32_t)b[0] | ((uint32_t)b[1] << 8) |
         ((uint32_t)b[2] << 16) | ((uint32_t)b[3] << 24);
    return 1;
}
int inode_bitmap_save(const InodeBitmap *map, const char *filename) {
    if (!filename || !inode_bitmap_validate(map)) return 0;
    FILE *f = fopen(filename, "wb");
    if (!f) return 0;
    int ok = fwrite("INBM", 1, 4, f) == 4 &&
             write_u32(f, 1) && write_u32(f, INODE_COUNT) &&
             write_u32(f, map->allocated) &&
             fwrite(map->bits, 1, INODE_BITMAP_BYTES, f) == INODE_BITMAP_BYTES &&
             write_u32(f, checksum(map->bits, INODE_BITMAP_BYTES));
    if (fclose(f) != 0) ok = 0;
    return ok;
}
int inode_bitmap_load(InodeBitmap *map, const char *filename) {
    if (!map || !filename) return 0;
    FILE *f = fopen(filename, "rb");
    if (!f) return 0;
    char magic[4];
    uint32_t version, count, allocated, stored_checksum;
    InodeBitmap candidate;
    int ok = fread(magic, 1, 4, f) == 4 &&
             memcmp(magic, "INBM", 4) == 0 &&
             read_u32(f, &version) && version == 1 &&
             read_u32(f, &count) && count == INODE_COUNT &&
             read_u32(f, &allocated) && allocated <= INODE_COUNT &&
             fread(candidate.bits, 1, INODE_BITMAP_BYTES, f) == INODE_BITMAP_BYTES &&
             read_u32(f, &stored_checksum) &&
             checksum(candidate.bits, INODE_BITMAP_BYTES) == stored_checksum &&
             fgetc(f) == EOF;
    if (fclose(f) != 0) ok = 0;
    if (!ok) return 0;
    candidate.allocated = allocated;
    if (!inode_bitmap_validate(&candidate)) return 0;
    *map = candidate;
    return 1;
}
