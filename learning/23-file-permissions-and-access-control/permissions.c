#include "permissions.h"
int permission_init(FilePermission *file,uint32_t owner,uint32_t group,unsigned mode) {
    if(!file || mode>0777u) return -1;
    *file=(FilePermission){owner,group,mode};return 0;
}
int permission_check(const FilePermission *file,UserIdentity user,unsigned request) {
    if(!file || !request || (request & ~(FS_READ|FS_WRITE|FS_EXEC))) return 0;
    unsigned grant;
    if(user.uid==file->owner) grant=(file->mode>>6)&7u;
    else if(user.primary_gid==file->group) grant=(file->mode>>3)&7u;
    else grant=file->mode&7u;
    return (grant&request)==request;
}
int permission_chmod(FilePermission *file,UserIdentity actor,unsigned mode) {
    if(!file || actor.uid!=file->owner || mode>0777u) return -1;
    file->mode=mode;return 0;
}
int permission_chown(FilePermission *file,UserIdentity actor,uint32_t new_owner,uint32_t new_group) {
    /* Educational rule: only current owner may transfer ownership. */
    if(!file || actor.uid!=file->owner) return -1;
    file->owner=new_owner;file->group=new_group;return 0;
}
