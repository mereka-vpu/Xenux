#include <xenux/vfs.h>
#include <xenux/kernel.h>

// Minimal devfs stub

int devfs_mount(struct superblock *sb, const char *device) {
    kprint("devfs: mounted\n");
    return 0;
}

int devfs_unmount(struct superblock *sb) {
    kprint("devfs: unmounted\n");
    return 0;
}

struct vfs_ops devfs_ops = {
    .mount = devfs_mount,
    .unmount = devfs_unmount,
};
