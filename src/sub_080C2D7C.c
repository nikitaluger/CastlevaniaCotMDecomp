


extern void unpackFloatBits(u32 *src, s32 *dst);

s32 sub_080C2D7C(u32 arg0)
{
    s32 v[4];
    s32 t1;
    s32 t2;
    s32 t3;
    s32 e;
    s32 r;
    s32 big;

    unpackFloatBits(&arg0, v);
    t1 = 0;
    if (v[0] == 2) {
        t1 = 1;
    }
    if (t1) {
        return 0;
    }
    t2 = 0;
    if ((u32)v[0] <= 1) {
        t2 = 1;
    }
    if (t2) {
        return 0;
    }
    t3 = 0;
    if (v[0] == 4) {
        t3 = 1;
    }
    if (t3) {
        big = 0x7FFFFFFF;
        return v[1] == 0 ? big : big + 1;
    }
    e = v[2];
    if (e < 0) {
        return 0;
    }
    if (e > 30) {
        big = 0x7FFFFFFF;
        return v[1] == 0 ? big : big + 1;
    }
    r = (u32)v[3] >> (30 - e);
    if (v[1] != 0) {
        r = -r;
    }
    return r;
}



