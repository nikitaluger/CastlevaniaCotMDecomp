extern s32 D_02025B74;

s32 sub_08001588(s32 loId, s32 hiId, s32 base) {
    s32 lo = loId & 0x3FFF;
    s32 hi = hiId & 0x3FFF;
    u8 *p = (u8 *)(base + 0xBC);
    u8 *end = *(u8 **)0x02025B74;
    if (p < end) {
        do {
            s32 v = *(u16 *)p & 0x3FFF;
            if (lo <= v && v <= hi)
                return (s32)p;
            p += 0xBC;
        } while (p < end);
    }
    return NULL;
}
