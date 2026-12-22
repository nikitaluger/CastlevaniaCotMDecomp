extern u8 D_020227EC[];
s32 sub_08006680(s32, s32);
s32 updateAnimationRange(s32 arg0_in, s32 arg1) {
    u8 *p; s32 r4, r5; s32 a, b, c, v; s32 z;
    if ((((s32)c & ~(s32)c) != 0)) { c = 0; }
    r4 = arg1 - arg0_in + 1; r5 = arg0_in;
    if (arg0_in <= arg1) {
        u8 *base = D_020227EC; u32 off = arg0_in * 0x48 + 0x40;
        p = base + off; z = 0;
        do {
            a = *(s32 *)p; b = *(s32 *)(p + 4); c = (a) + (b); *(s32 *)p = c;
            if (b < 0) { if (c > 0) goto tail; v = z; *(s32 *)p = v; r4 -= 1;

 goto tail; }
            else { v = 0x00FFFFFF; if (c <= v) goto tail; v = v + 1; }
*(s32 *)p = v; r4 -= 1;
        tail: p += 0x48; r5 += 1;
        } while (r5 <= arg1);
    }
    { sub_08006680(arg0_in, arg1); }
    if (r4 != 0) return 0;
    return 1;
}
