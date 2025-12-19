#include <xenux/vfs.h>
#include <xenux/kernel.h>

// Minimal VFS Implementation Stubs

int vfs_open(const char *path, int flags, struct file **file) {
    kprint("vfs_open: ");
    kprint(path);
    kprint("\n");
    // TODO: Implement path lookup and file creation
    return -1;
}

int vfs_read(struct file *file, void *buf, size_t count, ssize_t *bytes_read) {
    // TODO
    return -1;
}

int vfs_write(struct file *file, const void *buf, size_t count, ssize_t *bytes_written) {
    // TODO
    return -1;
}

int vfs_close(struct file *file) {
    // TODO
    return -1;
}
