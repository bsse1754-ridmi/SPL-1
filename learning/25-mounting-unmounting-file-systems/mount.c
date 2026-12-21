#include "mount.h"
#include <stddef.h>
void fs_format(Mount *m, uint32_t blocks) {
    if (!m) return;
    m->sb=(Superblock){FS_MAGIC,FS_VERSION,blocks,1};
    m->mounted=0; m->read_only=0;
}
int fs_mount(Mount *m, int read_only) {
    if (!m || m->mounted || m->sb.magic!=FS_MAGIC ||
        m->sb.version!=FS_VERSION || m->sb.blocks==0 ||
        (!read_only && !m->sb.clean)) return -1;
    m->mounted=1; m->read_only=!!read_only; return 0;
}
int fs_mark_write(Mount *m) {
    if (!m || !m->mounted || m->read_only) return -1;
    m->sb.clean=0; return 0;
}
int fs_unmount(Mount *m) {
    if (!m || !m->mounted) return -1;
    if (!m->read_only) m->sb.clean=1;
    m->mounted=0; m->read_only=0; return 0;
}
