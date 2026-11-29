extern s32 divideInt(s32, s32);
extern void *gTrigFuncTable[6];

s32 updatePartJoin(u8 *arg0, u8 *arg1) {
    u8 *q = *(u8 **)(*(u8 **)arg1 + 0x38);
    u8 *s = *(u8 **)(*(u8 **)arg1 + 0x3C);
    s32 d1, d2;
    s32 v;
    s32 v1, v2;
    u8 state;

    if (!*(u8 **)arg1) return 1;

    *(s32 *)(arg1 + 8) = *(s32 *)(arg1 + 8) + (s32)0xFFFF8000;
    if (*(s32 *)(arg1 + 8) <= 0x3FFFF) {
        if (*(u8 *)(arg1 + 0x10) != 4) {
            ((void (*)(u8 *))*(u32 *)(*(u8 **)arg1 + 0x24))(*(u8 **)arg1);
            *(u32 *)arg1 = 0;
            goto return_one;
        }
        *(u8 *)(q + 0x2A) &= 0xBF;
        goto return_one;
    }

    goto main;

return_one:
    return 1;

main:
    *(u16 *)(q + 8) = *(u16 *)(q + 8) + 0x400;
    v = divideInt(*(s32 *)(arg1 + 0xC) << 4, *(volatile s32 *)(arg1 + 8)) << 4;
    if ((u32)v > 0x10000) v = 0xFFFF;
    *(u16 *)(q + 4) = v;
    *(u16 *)(q + 6) = v;

    d1 = ((s32 (*)(s32))gTrigFuncTable[0])(*(s32 *)(arg1 + 4) + 0x4000);
    v1 = *(s32 *)(arg0 + 0x16C) + (*(s32 *)(arg1 + 8) >> 8) * (d1 >> 8);

    d2 = ((s32 (*)(s32))gTrigFuncTable[0])(*(s32 *)(arg1 + 4));
    v2 = *(s32 *)(arg0 + 0x170) + (*(s32 *)(arg1 + 8) >> 8) * (d2 >> 8);

    state = *(u8 *)(arg1 + 0x10);
    switch (state) {
    case 0: *(u32 *)(*(u8 **)arg1 + 0x5C) = v1; *(u32 *)(((u8 *volatile *)arg1)[0] + 0x6C) = v2; break;
    case 1:
    case 2: *(u32 *)(*(u8 **)arg1 + 0x6C) = v1; *(u32 *)(((u8 *volatile *)arg1)[0] + 0x7C) = v2; break;
    case 3:
    case 4: *(s32 *)(s + 8) = v1; *(s32 *)(s + 0xC) = v2; break;
    }
    *(s32 *)(arg1 + 4) += 0x200;
    return 0;
}
