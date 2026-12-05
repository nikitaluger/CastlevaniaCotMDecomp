void releaseProjectileSlotsStep5(void *arg0)
{
    u8 *base;
    u32 mask;
    void *zero;
    void **p;
    s32 i;
    void *q;
    u16 *vp;
    u16 v;

    base = *(u8 **)((u8 *)arg0 + 0x3C);
    mask = 2;
    zero = 0;
    p = (void **)(base + 0x70);
    i = 9;
    do {
        q = *p;
        if (q != 0) {
            vp = (u16 *)((u8 *)q + 0x6C);
            v = *vp;
            *vp = (u16)(v | mask);
            *p = zero;
        }
        p++;
    } while (--i >= 0);
}
