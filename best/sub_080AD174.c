extern s32 divideInt(s32, s32);
extern void *gTrigFuncTable[6];

s32 sub_080AD174(u8 *arg0, u8 *arg1) {
    u8 *s = *(u8 **)(*(u8 **)arg1 + 0x3C);
    u8 *q = *(u8 **)(*(u8 **)arg1 + 0x38);
    u8 *p = *(u8 **)arg1;
    s32 timer, d1, d2;
    u32 v;
    s32 v1, v2;
    u8 state;

    if (!p) return 1;

    timer = *(s32 *)(arg1 + 8) + (s32)0xFFFF8000;
    *(s32 *)(arg1 + 8) = timer;
    if (timer <= 0x3FFFF) {
        if (*(u8 *)(arg1 + 0x10) == 4) {
            *(u8 *)(q + 0x2A) &= 0xBF;
            return 1;
        }
        ((void (*)(u8 *))*(u32 *)(p + 0x24))(p);
        *(u32 *)arg1 = 0;
        return 1;
    }

    do { *(u16 *)(q + 8) = *(u16 *)(q + 8) + 0x400;
    d1 = divideInt(*(s32 *)(arg1 + 0xC) << 4, timer);
    v = d1 << 4;
    if (v > 0x10000) v = 0xFFFF;
    *(u16 *)(q + 4) = v;
    *(u16 *)(q + 6) = v;

    d1 = ((s32 (*)(s32))gTrigFuncTable[0])(*(s32 *)(arg1 + 4) + 0x4000);
    v1 = (timer >> 8) * (d1 >> 8);
    v1 += *(s32 *)arg1;

    d2 = ((s32 (*)(s32))gTrigFuncTable[0])(*(s32 *)(arg1 + 4)); } while (0);
    v2 = (timer >> 8) * (d2 >> 8);
    v2 += *(s32 *)arg1;

    state = *(u8 *)(arg1 + 0x10);
    if (state > 4) {
        *(s32 *)(arg1 + 4) = state + 0x200;
        return 0;
    }
    switch (state) {
    case 0: *(u32 *)(p + 0x5C) = v1; *(u32 *)(p + 0x6C) = v2; break;
    case 1:
    case 2: *(u32 *)(p + 0x6C) = v1; *(u32 *)(p + 0x7C) = v2; break;
    case 3:
    case 4: *(u32 *)(s + 8) = v1; *(u32 *)(s + 0xC) = v2; break;
    }
    *(s32 *)(arg1 + 4) += 0x200;
    return 0;
}
