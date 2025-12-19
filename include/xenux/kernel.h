#ifndef _XENUX_KERNEL_H
#define _XENUX_KERNEL_H

#include <xenux/types.h>

void panic(const char *message);
void kprint(const char *message);

#endif // _XENUX_KERNEL_H
