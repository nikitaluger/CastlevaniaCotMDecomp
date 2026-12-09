void sub_080C0758(void *);

void sub_080C05CC(u8 *a0)
{
    s32 n = *(u8 *)(a0 + 8);
    u8 *p = *(u8 **)(a0 + 0x2C);

    while (n > 0) {
        if (p[0] & 0x80) {
            if (p[0] & 0x40) {
                sub_080C0758(p);
                p[0] = 0x80;
                p[15] = 2;
                p[19] = 0x40;
                p[25] = 0x16;
                p[0x24] = 1;
            }
        }
        n--;
        p += 0x50;
    }
}
