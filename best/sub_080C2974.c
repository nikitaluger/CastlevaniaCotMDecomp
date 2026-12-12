extern void sub_080C25B8(u32 *src, s32 *dst);
extern u32 packFloatBits(u32 *v);

u32 sub_080C2974(u32 a, u32 b)
{
    s32 v[4];
    s32 w[4];
    s32 *vp;
    s32 *wp;
    u32 *res;
    u32 *res_1;
    u32 *res_2;
    u32 t;
    u32 t_1;
    u32 t_2;
    u32 t_3;
    u32 t_4;
    u32 t_5;
    u32 n;
    u32 mag;
    u32 acc;
    u32 bit;
    s32 temp;

    sub_080C25B8(&a, v);
    sub_080C25B8(&b, w);
    vp = v;
    wp = w;
    t_1 = 0;
    bit = (u32)vp[0];
    if (bit <= 1) {
        t_1 = 1;
    }
    if (t_1) {
        res = (u32 *)vp;
        goto done;
    }
    t_2 = 0;
    if ((u32)wp[0] <= 1) {
        t_2 = 1;
    }
    if (t_2) {
        res = (u32 *)wp;
        goto done;
    }
    temp = wp[1];
    vp[1] ^= temp;
    t = 0;
    if (vp[0] == 4) {
        t = 1;
    }
    if (!t) {
        t_3 = 0;
        if (vp[0] == 2) {
            t_3 = 1;
        }
        if (!t_3) {
            t_4 = 0;
            if (wp[0] == 4) {
                t_4 = 1;
            }
            if (!t_4) {
                vp[3] = 0;
                vp[2] = 0;
                res = (u32 *)vp;
                goto done;
            }
            t_5 = 0;
            if (wp[0] == 2) {
                t_5 = 1;
            }
            if (t_5) {
                vp[0] = 4;
                goto lde;
            }
            vp[2] = vp[2] - wp[2];
            n = (u32)vp[3];
            mag = (u32)wp[3];
            if (n < mag) {
                n <<= 1;
                vp[2] = vp[2] - 1;
            }
            bit = 0x40000000;
            acc = 0;
            do {
                if (n >= mag) {
                    acc |= bit;
                    n -= mag;
                }
                bit >>= 1;
                n <<= 1;
            } while (bit != 0);
            if ((acc & 0x7F) == 0x40) {
                if (((acc & 0x80) != 0) || (n != 0)) {
                    acc += 0x40;
                }
            }
            vp[3] = (s32)acc;
        }
    }
    if (vp[0] != wp[0]) {
        res_1 = (u32 *)vp;
    } else {
        res_2 = (u32 *)0x02021E68;
    }
    goto done;
lde:
    res = (u32 *)vp;
done:
    return packFloatBits(res);
}
