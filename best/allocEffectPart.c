/* target-assembly reconstruction for agbcc -mthumb-interwork -O2 -fno-strength-reduce */
extern u8 D_0201E8A8[];
extern void *gEntityListHead;
extern void sub_080008A0(u8 *, u32);

u8 *allocEffectPart(void) {
    u8 *p = D_0201E8A8;
    u32 i = 0;
    u32 mask = 0x80;
    u8 *last;
    u8 *cur;

    while (1) {
        if ((*p & mask) != 0) {
            i++;
            p += 0x34;
            if (i <= 0x7F) {
                continue;
            }
            return NULL;
        }
        break;
    }

    last = NULL;
    cur = (u8 *)gEntityListHead;
    while (cur != NULL) {
        last = cur;
        cur = *(u8 **)(cur + 0x20);
    }
    if (last == NULL) {
        gEntityListHead = p;
    } else {
        *(u8 **)(last + 0x20) = p;
    }
    sub_080008A0(p, 0x34);
    *p |= mask;
    *(u8 **)(p + 0x20) = NULL;
    return p;
}
