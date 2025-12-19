#ifndef _XENUX_VFS_H
#define _XENUX_VFS_H

#include <xenux/types.h>

#define MAX_PATH 1024
#define MAX_FILES 1024

// Forward declarations
struct vnode;
struct file;
struct superblock;
struct vfs_ops;
struct vnode_ops;

enum vtype {
    V_NONE,
    V_REG,
    V_DIR,
    V_CHR,
    V_BLK,
    V_FIFO,
    V_LNK,
    V_SOCK
};

struct vnode {
    enum vtype type;
    int ref_count;
    struct superblock *sb;
    struct vnode_ops *ops;
    void *data; // Filesystem specific data
};

struct file {
    struct vnode *vnode;
    off_t offset;
    int flags;
    int ref_count;
};

struct superblock {
    struct vfs_ops *ops;
    struct vnode *root;
    void *data; // Filesystem specific data
};

struct vnode_ops {
    int (*read)(struct vnode *vn, void *buf, size_t count, off_t offset, ssize_t *bytes_read);
    int (*write)(struct vnode *vn, const void *buf, size_t count, off_t offset, ssize_t *bytes_written);
    int (*create)(struct vnode *parent, const char *name, struct vnode **result);
    int (*lookup)(struct vnode *parent, const char *name, struct vnode **result);
    // Add more ops as needed
};

struct vfs_ops {
    int (*mount)(struct superblock *sb, const char *device);
    int (*unmount)(struct superblock *sb);
};

// Global VFS functions
int vfs_open(const char *path, int flags, struct file **file);
int vfs_read(struct file *file, void *buf, size_t count, ssize_t *bytes_read);
int vfs_write(struct file *file, const void *buf, size_t count, ssize_t *bytes_written);
int vfs_close(struct file *file);

#endif // _XENUX_VFS_H
