#include <xenux/vfs.h>
#include <xenux/kernel.h>

// Minimal tmpfs stub

int tmpfs_mount(struct superblock *sb, const char *device) {
    kprint("tmpfs: mounted\n");
    return 0;
}

int tmpfs_unmount(struct superblock *sb) {
    kprint("tmpfs: unmounted\n");
    return 0;
}

struct vfs_ops tmpfs_ops = {
    .mount = tmpfs_mount,
    .unmount = tmpfs_unmount,
};
