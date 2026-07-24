#ifndef MMAN_H
# define MMAN_H

#include "multiboot.h"

# define PAGE_SIZE 4096
# define PHYS_MAX_FRAMES 1048576 // (0x100000000U / PAGE_SIZE) 4GB / 4KB

extern u8   kernel_start[];
extern u8   kernel_end[];

void    phys_init(void);
u32     phys_alloc_frame(void);
void    phys_free_frame(u32 phys_addr);
u32     phys_free_frame_count(void);

#endif