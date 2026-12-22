extern s32 getAngleFromDelta(s32 a, s32 b);
extern s32 fixedPointDistance(s32 a, s32 b);
extern s32 divInt32(s32 a, s32 b);
extern s32 sub_080C31E0(s32 a, u32 fn);

#define TRIGA(x) sub_080C31E0((x), *(u32 *)0x08671BFC)
#define TRIGB(x) sub_080C31E0((x), *(u32 *)0x08671C00)
#define TRIGC(x) sub_080C31E0((x), *(u32 *)0x08671C04)

s32 sub_08004D74(u32 a0, u8 *st, u8 *dst, s32 start, s32 endrow)
{
    u8 *rowPtr;
    s32 v12;
    s32 v16;
    s32 v20;
s32 __repair_phase_v20;
    s32 v24;
    s32 step;
    s32 a32;
    s32 a36;
    s32 b32;
    s32 b36;
    s32 div1;
    s32 div2;
    s32 c48;
    s32 d52;
    
    s32 g64;
    s32 e56;
    s32 w;
    s32 h;
    s32 dep;
    s32 mid;
    s32 half;
    s32 ib;
    s32 ia;
    s32 ang;
    s32 tb0;
    s32 tb1;
    s32 endAng;
    s32 t;
    s32 t_1_;
    s32 t_1;
    s32 n;
    s32 n_1;
    s32 row;
    s32 cur;
    s32 scratch;
    u32 *dma;

    a0 = 0;
    dma = (u32 *)0x040000D4;
    dma[0] = (u32)&a0;
    cur = (start << 4); dma[1] = (u32)dst + cur;
    dma[2] = ((endrow - start + 1) << 2) | 0x85000000;

    w = *(s32 *)(st + 0x0C) - *(s32 *)(st + 0x00);
    h = *(s32 *)(st + 0x10) - *(s32 *)(st + 0x04);
    t = *(s32 *)(st + 0x14); dep = t - *(s32 *)(st + 0x08);

    v16 = getAngleFromDelta(dep, w);
    v12 = getAngleFromDelta(fixedPointDistance(w, dep), h);

    mid = (start + endrow) >> 1;
    half = *(s16 *)(st + 0x22);
    step = divInt32((half << 16) + 0x8000, mid - start);

    ang = v12 - half;
    endAng = (s32)((u32)(step * (endrow - mid)) >> 16) + v12;

    if (v12 <= 0x4000) {
        ib = getAngleFromDelta(*(s32 *)(st + 0x1C), h);
        if ((h < 0 ? -h : h) < *(s32 *)(st + 0x18))
            ia = getAngleFromDelta(*(s32 *)(st + 0x18), h);
        else
            ia = -1;
    } else {
        ia = getAngleFromDelta(*(s32 *)(st + 0x1C), h);
        if ((h < 0 ? -h : h) < *(s32 *)(st + 0x18))
            ib = getAngleFromDelta(*(s32 *)(st + 0x18), h);
        else
            ib = -1;
    }


    if (ia != -1) {
        ang <<= 16;
        t = ia << 16;
        while ((u32)ang < (u32)t) {
            ang += step;
            start++;
        }
        ang = (u32)ang >> 16;
    }
    g64 = ang << 16;
    e56 = ang - v12;

    if (ib != -1) {

        endAng <<= 16;
        ib = ib << 16;
        while ((u32)ib < (u32)endAng) {
            endAng -= step;
            endrow--;
        }
        endAng = (u32)endAng >> 16;
    }

    v20 = TRIGA(v16 + 0x4000);
    v24 = TRIGA(v16);
    scratch = ((s32) (h >> 16)) * TRIGB(*(s16 *)(st + 0x20));
    d52 = scratch >> 11;

    a32 = *(s32 *)(st + 0x00);
    b32 = a32;
    a36 = *(s32 *)(st + 0x08);
    b36 = a36;

    t = TRIGC(ang);
    n_1 = TRIGA(e56 + 0x4000);
    t_1_ = (d52 * t) >> 16;
    n = (n_1 * t_1_) >> 16;

    a36 -= (n * v20) >> 5;
    tb1 = TRIGC(endAng);

    a32 += (n * v24) >> 5;
    n = TRIGA((endAng - v12) + 0x4000);
    t_1_ = (d52 * tb1); t_1 = t_1_ >> 16;
    n = (t_1 * n) >> 16;
    b32 += (v24 * n) >> 5;
    b36 -= (v20 * n) >> 5;

    tb0 = (TRIGB(ang) * ((s32) (h >> 16))) >> 16;
    do { tb1 = (TRIGB(endAng) * ((s32) (h >> 16))) >> 16;

    a32 += tb0 * v20;
    a36 += tb0 * v24; } while (0);
    b32 += v20 * tb1;
    b36 += v24 * tb1;

    e56 = tb1 - tb0;
    div1 = divInt32(b32 - a32, e56);
    div2 = divInt32(b36 - a36, e56);

    t = v20;
    (void)&__repair_phase_v20;
    __repair_phase_v20 = -v24;
    v24 = t;

    c48 = divInt32(c48, 0x78) >> 4;

    ang = g64;
    row = start;
    g64 = endrow << 16;
    if (start > endrow)
        goto done;
    rowPtr = dst + (start << 4);
    do {
        cur = (u32)ang >> 16;
        t = TRIGC(cur);
        v20 = TRIGA((cur - v12) + 0x4000);
        v16 = (c48 * t); t = v16 >> 16;
        n = (t * n) >> 15;

        *(u16 *)(rowPtr + 0) = (n * __repair_phase_v20) >> 21;
        *(u16 *)(rowPtr + 6) = (n * __repair_phase_v20) >> 21;
        *(u16 *)(rowPtr + 4) = (n * v24) >> 21;
        *(u16 *)(rowPtr + 2) = 0 - ((n * v24) >> 21);

        t = (TRIGB(cur) * ((s32) (h >> 16))) >> 16;
        t -= tb0;

        *(s32 *)(rowPtr + 8) = (div1 * t + a32) >> 8;
        *(s32 *)(rowPtr + 12) = (div2 * t + a36) >> 8;

        ang += step;
        rowPtr += 16;
        row++;
    } while (row <= endrow);
done:
    return g64 | start;
}
