extern s32 sub_080059DC(s32, s32);
extern s32 divideInt(s32, s32);

void sub_080A8374(s32 a, s32 b, s32 c, s32 da, s32 db, s32 dc, u8 *p)
{
    u8 *e;
    s32 i;
    s32 off1;
    s32 off2;
    s32 d;
    s32 scale;
    s32 x;
    s32 y;
    s32 z;

    *(s32 *)(p + 4) = 0;
    *(s32 *)(p + 8) = 0;
    *(s32 *)(p + 0xC) = 0;

    e = p + 4;
    i = 1;
    off1 = 0;
    off2 = 0x14;

    do {
        d = sub_080059DC(sub_080059DC(a, b), c);
        scale = 0x800;
        if (i <= 6) {
            scale = 0x1200;
        }
        x = divideInt(scale * a, d) << 8;
        y = divideInt(scale * b, d) << 8;
        z = divideInt(scale * c, d) << 8;

        *(s32 *)(e + 0x14) = *(s32 *)(e) + x;
        *(s32 *)(p + 8 + off2) = *(s32 *)(p + 8 + off1) + y;
        *(s32 *)(p + 0xC + off2) = *(s32 *)(p + 0xC + off1) + z;

        a += da;
        b += db;
        c += dc;
        e += 0x14;
        off1 += 0x14;
        off2 += 0x14;
        i++;
    } while (i <= 7);
}
