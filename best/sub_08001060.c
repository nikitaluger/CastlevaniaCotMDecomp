extern void *sub_08001034(void);
extern u8 D_02021EA8[];

s32 sub_08001060(s32 arg0, s32 arg1) {
    s32 ret;
    u8 *base = D_02021EA8;
    u8 *node;
    u8 *gs;
    u8 *buckets;
    u8 *cur;
    u8 *prev;
    s32 curKey;
    s32 next;
    s32 neg;
    s32 hash;
    ret = 0;
    node = sub_08001034();
    if (node == 0) return -1;
    *(s16 *)(node + 4) = arg0;
    *(s32 *)node = arg1;
    gs = base - 24;
    *(u32 *)gs |= 0x40000000;
    hash = *(u16 *)(gs + 12) << 2;
    buckets = base + 0x100;
    cur = *(u8 **)(buckets + hash);
    if (cur == 0) goto empty;
    curKey = *(s16 *)(cur + 4);
    if (arg0 > curKey) goto walk;
    if (arg0 == curKey) goto replace;
    *(u16 *)(node + 6) = (s32)(cur - base) >> 3;
    *(u32 *)(buckets + (*(u16 *)(gs + 12) << 2)) = (u32)node;
    return 0;
walk:
    prev = cur;
    next = *(s16 *)(cur + 6);
    neg = -1;
    if (next == -1) goto check;
    if (curKey > arg0) goto insbefore;
    loop_0: {
        neg = -1;
        prev = cur;
        cur = base + (next << 3);
        next = *(s16 *)(cur + 6);
        if (next == -1) goto check;
    } if (*(s16 *)(cur + 4) <= arg0) { goto loop_0; }
insbefore:
    if (*(s16 *)(cur + 6) != -1) cur = prev;
check:
    if (*(s16 *)(cur + 4) == arg0) goto replace;
    *(u16 *)(node + 6) = *(u16 *)(cur + 6);
    *(u16 *)(cur + 6) = (s32)(node - base) >> 3;
    return ret;
replace:
    *(s32 *)node = 0;
    ret = *(s32 *)cur;
    *(s32 *)cur = arg1;
    return ret;
empty:
    *(u16 *)(node + 6) = 0xFFFF;
    *(u32 *)(buckets + (*(u16 *)(gs + 12) << 2)) = (u32)node;
    return ret;
}
