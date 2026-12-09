typedef struct MemBlock {
    struct MemBlock *next;
    u16 flags;
    u16 avail;
} MemBlock;

extern MemBlock D_020202B8;
extern u8 D_06010000[];
void *sub_08000A70(u32, u32, u32);

u8 *sub_08016408(u32 size)
{
    u32 n;
    MemBlock *cur;
    MemBlock *nw;
    u32 rem;
    u16 f;
    u32 m;

    n = (size + 31) >> 5;
    cur = &D_020202B8;
    while (1) {
        if ((cur->flags & 0x8000) == 0) {
            if (cur->avail >= n) {
                rem = cur->avail - n;
                if (rem != 0) {
                    nw = (MemBlock *)sub_08000A70(0, 8, 4);
                    if (nw == 0) return 0;
                    nw->flags = cur->flags + n;
                    nw->avail = rem;
                    nw->next = cur->next;
                    cur->flags = cur->flags | 0x8000;
                    cur->avail = n;
                    cur->next = nw;
                } else {
                    cur->flags = cur->flags | 0x8000;
                    cur->avail = n;
                }
                f = cur->flags;
                m = ~0x8000;
                return &D_06010000[((u32)f & m) * 32];
            }
            if (cur->next == &D_020202B8) return 0;
        }
        cur = cur->next;
    }
}
