#include "permissions.h"
#include <assert.h>
#include <stdio.h>
int main(void) {
    FilePermission file;
    UserIdentity owner={100,10},member={200,10},guest={300,30};
    assert(permission_init(&file,100,10,0640)==0);
    assert(permission_check(&file,owner,FS_READ|FS_WRITE));
    assert(!permission_check(&file,member,FS_WRITE));
    assert(permission_check(&file,member,FS_READ));
    assert(!permission_check(&file,guest,FS_READ));
    assert(permission_chmod(&file,guest,0666)==-1);
    assert(permission_chmod(&file,owner,0644)==0);
    assert(permission_check(&file,guest,FS_READ));
    assert(!permission_check(&file,guest,FS_WRITE));
    assert(permission_chown(&file,owner,200,10)==0);
    assert(!permission_check(&file,owner,FS_WRITE));
    assert(permission_check(&file,member,FS_WRITE));
    puts("Learning 23 PASS: owner/group/other permissions, chmod, ownership checks");
    return 0;
}
