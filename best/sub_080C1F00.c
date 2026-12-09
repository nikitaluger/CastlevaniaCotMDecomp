extern void sub_080C18AC(u32 *src, s32 *dst);
extern u32 sub_080C1764(u32 *v);

u32 sub_080C1F00(u32 a, u32 b, u32 c, u32 d)
{
    s32 v[5];
    s32 w[5];
    s32 *vp;
    u32 *res;
    u32 t;
    u64 m;
    u64 wm;
    u64 acc;
    u64 bit;

    sub_080C18AC(&a, v);
    sub_080C18AC(&c, w);
    vp = v;
    t = 0;
    if ((u32)vp[0] <= 1) {
        t = 1;
    }
    if (t) {
        res = (u32 *)vp;
        goto done;
    }
    t = 0;
    if ((u32)w[0] <= 1) {
        t = 1;
    }
    if (t) {
        res = (u32 *)w;
        goto done;
    }
    vp[1] ^= w[1];
    t = 0;
    if (vp[0] == 4) {
        t = 1;
    }
    if (!t) {
        t = 0;
        if (vp[0] == 2) {
            t = 1;
        }
        if (!t) {
            goto leq;
        }
    }
    if (vp[0] != w[0]) {
        res = (u32 *)vp;
    } else {
        res = (u32 *)0x02021E50;
    }
    goto done;
leq:
    t = 0;
    if (w[0] == 4) {
        t = 1;
    }
    if (t) {
        vp[3] = 0;
        vp[4] = 0;
        res = (u32 *)vp;
        goto done;
    }
    t = 0;
    if (w[0] == 2) {
        t = 1;
    }
    if (t) {
        vp[0] = 4;
        goto lval;
    }
    vp[2] = vp[2] - w[2];
    m = ((u64)(u32)vp[4] << 32) | (u64)(u32)vp[3];
    wm = ((u64)(u32)w[4] << 32) | (u64)(u32)w[3];
    if (wm > m) {
        m <<= 1;
        vp[2] = vp[2] - 1;
    }
    acc = 0;
    bit = 1ULL << 60;
    do {
        if (m >= wm) {
            acc |= bit;
            m -= wm;
        }
        bit >>= 1;
        m <<= 1;
    } while (bit != 0);
    if ((acc & 0xFF) == 0x80) {
        if (((acc & 0x100) != 0) || (m != 0)) {
            acc += 0x80;
        }
    }
    vp[3] = (s32)(u32)acc;
    vp[4] = (s32)(u32)(acc >> 32);
lval:
    res = (u32 *)vp;
done:
    return sub_080C1764(res);
}

