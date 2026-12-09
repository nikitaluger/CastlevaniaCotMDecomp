void sub_08002F40(u16 *dst, s32 weight, u16 *from, u16 *to, s32 count)
{
    u16 *t;
    u16 *d;
    s32 temp;
    t = to;
    d = dst;

    if (count > 0) {
        u16 *f;
        do { f = from; } while (0);
        do {
            s32 a;
            s32 r;
            s32 g;
            s32 b;
            s32 v;
            a = *f;
            do { r = a & 0x1F; } while (0);
            g = (a >> 5) & 0x1F;
            b = (a >> 10) & 0x1F;
            v = *t;

            do { temp = ((v & 0x1F) - r) * weight >> 16;
            r += temp; } while (0);
            g += (((v >> 5) & 0x1F) - g) * weight >> 16;
            b += (((v >> 10) & 0x1F) - b) * weight >> 16;

            *d = (u16)((r & 0x1F) | ((g & 0x1F) << 5) | ((b & 0x1F) << 10));
            d++;
            t++;
            f++;
        } while (--count != 0);
    }
}
