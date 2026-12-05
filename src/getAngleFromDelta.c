
extern u16 D_080C4290[];
s32 sub_080C3824(s32 num, s32 denom);

s32 getAngleFromDelta(s32 arg0, s32 arg1)
{
    s32 r2;
    s32 r1;
    s32 val;

    if (arg1 == 0 && arg0 == 0)
        return 0;

    r2 = arg1;
    if (r2 < 0)
        r2 = -r2;
    r1 = arg0;
    if (r1 < 0)
        r1 = -r1;

    if ((u32)r2 < (u32)r1) {
        while (r2 & 0xFF800000) {
            r2 = (u32)r2 >> 1;
            r1 = (u32)r1 >> 1;
        }
        if (r1 == 0) {
            return ((arg1 >> 31) & 0x8000);
        } else {
            val = D_080C4290[sub_080C3824(r2 << 9, r1)];
            val = 0x4000 - val;
        }
    } else {
        while (r1 & 0xFF800000) {
            r2 = (u32)r2 >> 1;
            r1 = (u32)r1 >> 1;
        }
        if (r2 == 0) {
            s32 tmp = 0x4000;
            if (arg0 < 0)
                tmp = 0xC000;
            return tmp;
        } else {
            val = D_080C4290[sub_080C3824(r1 << 9, r2)];
        }
    }

    if (arg0 < 0) {
        if (arg1 < 0)
            return val + 0x8000;
        else
            return 0x10000 - val;
    } else {
        if (arg1 < 0)
            return 0x8000 - val;
        else
            return val;
    }
}
