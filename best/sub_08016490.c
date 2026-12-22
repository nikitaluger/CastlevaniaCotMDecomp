typedef struct MemBlock {
    struct MemBlock *next;
    u16 flags;
    u16 avail;
} MemBlock;

extern MemBlock gVramFreeList;
extern u8 gVramBase[];
void freeHeapBlock(void *);

void sub_08016490(u8 *ptr)
{
    u8 *__base_D_06010000;
    s32 __index_D_06010000;
    MemBlock *cur;
    MemBlock *prev;
    u16 f;
    u32 m;
    u32 addr;

    __base_D_06010000 = 0;

    if (ptr == 0)
        return;
    cur = &gVramFreeList;
    do { prev = 0; } while (0);
    while (1) {
        f = cur->flags;
        m = ~0x8000;
        __index_D_06010000 = (u32)f & m;
        __base_D_06010000 = gVramBase;
        addr = (u32)(__base_D_06010000 + __index_D_06010000 * 32);
        if ((u32)ptr == addr) {
            cur->flags = f & 0x7FFF;
            if (cur->next != &gVramFreeList && (cur->next->flags & 0x8000) == 0) {
                cur->avail = cur->avail + cur->next->avail;
                cur->next = cur->next->next;
                freeHeapBlock(cur->next);
            }
            if (prev == 0)
                return;
            if (prev->flags & 0x8000)
                return;
            prev->avail = prev->avail + cur->avail;
            prev->next = cur->next;
            freeHeapBlock(cur);
            return;
        }
        prev = cur;
        cur = cur->next;
    }
}
