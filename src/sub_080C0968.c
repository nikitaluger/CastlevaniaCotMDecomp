void sub_080C0968(void)
{
    u32 *base = *(u32 **)0x03007FF0;
    u32 magic = *base;
    u8 *p;
    s32 i;

    if (magic != 0x68736D53) return;
    *base = magic + 1;
    i = 12;
    p = (u8 *)base + 0x50;
    for (; i > 0; ) {
        *p = 0;
        i--;
        p += 0x40;
    }
    p = *(u8 **)((u8 *)base + 0x1C);
    if (p != 0) {
        for (i = 1; i <= 4; ) {
            ((void (*)(u32))(*(u32 *)((u8 *)base + 0x2C)))((u8)i);
            *p = 0;
            i++;
            p += 0x40;
        }
    }
    *base = 0x68736D53;
}
