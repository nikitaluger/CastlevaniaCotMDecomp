extern s32 sub_08005910(s32 a, s32 b);
extern s32 sub_080059DC(s32 a, s32 b);
extern s32 divInt32(s32 a, s32 b);

#define T1(x) ((s32(*)(s32)) * (u32 *)0x08004D68)(x)
#define T2(x) ((s32(*)(s32)) * (u32 *)0x08004D6C)(x)
#define T3(x) ((s32(*)(s32)) * (u32 *)0x08004D70)(x)

void sub_08004A14(u32 a0, u8 *st, u8 *dst, u32 start, u32 endrow)
{
    u8 *r6;
    s32 v12, v16, v20, v24;
    s32 step;
    s32 a32, a36, b40, b44, c48, d52, e56, f60, g64;
    s32 w, h, dep;
    s32 mid, half;
    s32 ia, ib;
    s32 ang;
    s32 row;
    s32 t;
    s32 n;
    s32 sp18;
    s32 sp1c;
    s32 sp14;
    s32 sp10;
    s32 sp0c;
    s32 sp08;
    u32 *dma;

    a0 = 0;
    dma = (u32 *)0x040000D4;
    dma[0] = (u32)&a0;
    dma[1] = (u32)dst + (start << 4);
    dma[2] = ((endrow - start + 1) << 2) | 0x85000000;

    w = *(s32 *)(st + 0x0C) - *(s32 *)(st + 0x00);
    h = *(s32 *)(st + 0x10) - *(s32 *)(st + 0x04);
    dep = *(s32 *)(st + 0x14) - *(s32 *)(st + 0x08);

    v16 = sub_08005910(dep, w);
    v12 = sub_08005910(sub_080059DC(w, dep), h);

    mid = (s32)(start + endrow) >> 1;
    half = *(s16 *)(st + 0x22);
    step = divInt32((half << 16) + 0x8000, mid - (s32)start);

    ang = v12 - half;
    g64 = (step * (s32)(endrow - mid) >> 16) + v12;

    if (v12 <= 0x4000) {
        ia = sub_08005910(*(s32 *)(st + 0x1C), h);
        if ((h < 0 ? -h : h) < *(s32 *)(st + 0x18))
            ib = sub_08005910(*(s32 *)(st + 0x18), h);
        else
            ib = -1;
    } else {
        v20 = sub_08005910(*(s32 *)(st + 0x1C), h);
        if ((h < 0 ? -h : h) < *(s32 *)(st + 0x18))
            ia = sub_08005910(*(s32 *)(st + 0x18), h);
        else
            ia = -1;
        ib = v20;
    }

    f60 = h >> 16;

    if (ia != -1) {
        s32 t_arm;
        ang <<= 16;
        t_arm = ia << 16;
        while (ang < t_arm) {
            ang += step;
            start++;
        }
        ang >>= 16;
    }
    g64 = ang << 16;
    e56 = ang - v12;

    if (ib != -1) {
        s32 row_arm;
        t = ib << 16;
        row_arm = g64;
        while (row_arm > t) {
            row_arm -= step;
            endrow--;
        }
        g64 = row_arm >> 16;
    }

    v20 = T1(v16 + 0x4000);
    v24 = T1(v16);
    c48 = f60 * T2(*(s16 *)(st + 0x20));
    d52 = c48 >> 11;

    a32 = *(s32 *)(st + 0x00);
    a36 = *(s32 *)(st + 0x08);

    b40 = T3(ang);
    t = d52 * b40 >> 16;
    n = (t * (T1(e56 + 0x4000))) >> 16;

    b40 = T3(g64);
    t = d52 * b40 >> 16;
    b44 = T1(g64 - v12 + 0x4000);
    g64 = (t * b44) >> 16;

    a32 += ((n * v24) >> 5);
    a36 -= ((n * v20) >> 5);
    a32 += ((t * v24) >> 5);
    a36 -= ((t * v20) >> 5);

    b40 = T2(ang) * f60 >> 16;
    b44 = T2(g64) * f60 >> 16;

    a32 += b40 * v20;
    a36 += b40 * v24;
    a32 += b44 * v20;
    a36 += b44 * v24;

    e56 = b44 - b40;
    t = a32 - *(s32 *)(st + 0x00);
    a32 = (a32 - a32);
    a32 = t;

    d52 = a36;
    c48 = divInt32(a32, e56);
    b40 = divInt32(a36 - *(s32 *)(st + 0x08), e56);

    v20 = -v24;
    v24 = d52;

    c48 = (s32)divInt32(c48, 0x78) >> 4;

    ang = g64;
    row = (s32)start;
    loop_goto_1:
    if (row <= (s32)endrow)
    {
        r6 = dst + (row << 4);
        t = (ang >> 16) - v12 + 0x8000;
        n = (T3(ang >> 16) * d52) >> 16;
        n = (n * T1(t)) >> 15;

        *(u16 *)(r6 + 0) = (u16)((n * v20) >> 21);
        *(u16 *)(r6 + 6) = (u16)((n * v20) >> 21);
        *(u16 *)(r6 + 4) = (u16)((n * v24) >> 21);
        *(u16 *)(r6 + 2) = (u16)(0 - ((n * v24) >> 21));

        f60 = (T2(ang >> 16) * f60) >> 16;

        *(s32 *)(r6 + 8) = (c48 * (f60 - b40) + a32) >> 8;
        *(s32 *)(r6 + 12) = (b40 * (f60 - b40) + a36) >> 8;

        ang += step;
        row++;
        goto loop_goto_1;
    }
}
