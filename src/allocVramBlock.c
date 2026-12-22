typedef struct MemBlock {
    struct MemBlock *next;
    u16 flags;
    u16 avail;
} MemBlock;

extern MemBlock gVramFreeList;
extern u8 gVramBase[];
void *sub_08000A70(u32, u32, u32);

/**
 * First-fit allocator over the VRAM block list: round the requested size up to 32-byte units, walk the
 * free list for a block with enough room (splitting off the remainder into a newly allocated
 * descriptor when it does not fit exactly), mark the block used and return the VRAM address of its
 * payload; returns NULL when no block is large enough.
 */
u8 *allocVramBlock(u32 size)
{
    u32 neededUnits;
    MemBlock *block;
    MemBlock *newBlock;
    u32 remaining;
    u16 blockFlags;
    u32 addrMask;

    neededUnits = (size + 31) >> 5;
    block = &gVramFreeList;
    while (1) {
        if ((block->flags & 0x8000) == 0) {
            if (block->avail >= neededUnits) {
                remaining = block->avail - neededUnits;
                if (remaining != 0) {
                    newBlock = (MemBlock *)sub_08000A70(0, 8, 4);
                    if (newBlock == 0) return 0;
                    newBlock->flags = block->flags + neededUnits;
                    newBlock->avail = remaining;
                    newBlock->next = block->next;
                    block->flags = block->flags | 0x8000;
                    block->avail = neededUnits;
                    block->next = newBlock;
                } else {
                    block->flags = block->flags | 0x8000;
                    block->avail = neededUnits;
                }
                blockFlags = block->flags;
                addrMask = ~0x8000;
                return &gVramBase[((u32)blockFlags & addrMask) * 32];
            }
            if (block->next == &gVramFreeList) return 0;
        }
        block = block->next;
    }
}
