#include "mman.h"
#include <libc.h>

struct multiboot_info *mb_info = 0;

/*
    Physical memory management
*/

static u32  frame_bitmap[PHYS_MAX_FRAMES / 32];
static u32  free_frames = 0;

static void bitmap_set(u32 frame)
{
    frame_bitmap[frame / 32] |= (1 << (frame % 32));
}

static void bitmap_clear(u32 frame)
{
    frame_bitmap[frame / 32] &= ~(1 << (frame % 32));
}

static u8   bitmap_get(u32 frame)
{
    return (frame_bitmap[frame / 32] >> (frame % 32)) & 1;
}

static void mark_used(u32 addr, u32 len)
{
    u32 first = addr / PAGE_SIZE;
    u32 last = (addr + len) / PAGE_SIZE;

    for (u32 frame = first; frame <= last; frame++)
    {
        if (!bitmap_get(frame))
        {
            bitmap_set(frame);
            if (free_frames)
                free_frames--;
        }
    }
}

static void mark_free(u32 addr, u32 len)
{
    u32 first = addr / PAGE_SIZE;
    u32 last = (addr + len) / PAGE_SIZE;

    for (u32 frame = first; frame <= last; frame++)
    {
        if (bitmap_get(frame))
        {
            bitmap_clear(frame);
            free_frames++;
        }
    }
}

void    phys_init(void)
{
    memset(frame_bitmap, 0xFF, sizeof(frame_bitmap));
    free_frames = 0;

    if (mb_info->flags & (1 << 6))
    {
        u8  *entry = (u8 *)mb_info->mmap_addr;
        u8  *end = entry + mb_info->mmap_length;

        while (entry < end)
        {
            struct multiboot_mmap_entry *mmap = (struct multiboot_mmap_entry *)entry;

            if (mmap->type == 1) // available
                mark_free(mmap->addr_low, mmap->len_low);

            entry += mmap->size + sizeof(u32);
        }
    }

    mark_used(0x0, 0x100000); // BIOS, VGA... We dont touch this bs
    mark_used((u32)kernel_start, (u32)kernel_end - (u32)kernel_start);
}

u32     phys_alloc_frame(void)
{
    for (u32 frame = 0; frame < PHYS_MAX_FRAMES; frame++)
    {
        if (!bitmap_get(frame))
        {
            bitmap_set(frame);
            free_frames--;
            return (frame * PAGE_SIZE);
        }
    }
    return (0);
}

void    phys_free_frame(u32 phys_addr)
{
    bitmap_clear(phys_addr / PAGE_SIZE);
    free_frames++;
}

u32     phys_free_frame_count(void)
{
    return (free_frames);
}
