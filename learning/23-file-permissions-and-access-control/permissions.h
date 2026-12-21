#ifndef LEARNING23_PERMISSIONS_H
#define LEARNING23_PERMISSIONS_H
#include <stdint.h>
#define FS_READ 4u
#define FS_WRITE 2u
#define FS_EXEC 1u
typedef struct { uint32_t owner; uint32_t group; unsigned mode; } FilePermission;
typedef struct { uint32_t uid; uint32_t primary_gid; } UserIdentity;
/* Simple owner/group/other mode model: 0..0777. No ACLs or superuser override. */
int permission_init(FilePermission *file,uint32_t owner,uint32_t group,unsigned mode);
int permission_check(const FilePermission *file,UserIdentity user,unsigned request);
int permission_chmod(FilePermission *file,UserIdentity actor,unsigned mode);
int permission_chown(FilePermission *file,UserIdentity actor,uint32_t new_owner,uint32_t new_group);
#endif
