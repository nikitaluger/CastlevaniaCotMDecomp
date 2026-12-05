void sub_0802697C(void *arg0)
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
    mask = 1;
    zero = 0;
    p = (void **)(base + 0x68);
    i = 4;
    do {
        q = *p;
        if (q != 0) {
            vp = (u16 *)((u8 *)q + 0x64);
            v = *vp;
            *vp = (u16)(v | mask);
            *p = zero;
        }
        p++;
    } while (--i >= 0);
}
