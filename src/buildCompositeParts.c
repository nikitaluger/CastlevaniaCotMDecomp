void sub_0801165C(u8 *a, s32 b);

void buildCompositeParts(u8 *arg0, u8 *arg1, u8 *arg2)
{
    s32 s;
    u32 i;
    s32 v;
    u8 **qa;
    s32 *sa;
    s32 *lo_p;
    s32 *hi_p;

    s = *(s8 *)(arg2 + 0x2E);
    switch (s) {
    case 0:
        return;
    case 1: {
        s32 t = *(u16 *)(arg0 + 2) & 0x10;
        s32 val = 0xFFFFF000;
        if (t) {
            val = 0x1000;
        }
        *(s32 *)(arg1 + 0x10) = val;
        if (*(s32 *)(arg2 + 0x20) < 0) {
            sub_0801165C(arg1, 0);
        }
        break;
    }
    case -1: {
        s32 t = *(u16 *)(arg0 + 2) & 0x10;
        s32 val = 0x1000;
        if (t) {
            val = 0xFFFFF000;
        }
        *(s32 *)(arg1 + 0x10) = val;
        if (*(s32 *)(arg2 + 0x20) > 0) {
            sub_0801165C(arg1, 0);
        }
        break;
    }
    }
    i = 0;
    qa = (u8 **)(arg2 + 0x0C);
    sa = (s32 *)(arg2 + 0x20);
    lo_p = (s32 *)0x081021F4;
    hi_p = lo_p + 1;
    for (; i <= 1; i++) {
        *(s32 *)(*(u8 **)((u8 *)qa + (i << 2)) + 0x5C) += *(s32 *)((u8 *)sa + (i << 2));
        v = *(s32 *)(*(u8 **)((u8 *)qa + (i << 2)) + 0x5C);
        if (v > *hi_p) {
            *(s32 *)(qa[i] + 0x5C) = *hi_p;
            sa[i] = -sa[i];
        } else if (v < *lo_p) {
            *(s32 *)(qa[i] + 0x5C) = *lo_p;
            sa[i] = -sa[i];
        }
        lo_p += 4;
        hi_p += 4;
    }
}
