void *sub_0805FAEC(s32, s32);

struct S_02025FF0_all {
    u8 _p1[0x1874];
    s32 particleType;
};
extern struct S_02025FF0_all gMainWorkspace;

void *sub_0808E5C8(s32 x, s32 y, s32 vx, s32 vy) {
    void *r = sub_0805FAEC(gMainWorkspace.particleType, 0x20A);
    if (r == NULL) return NULL;
    *(s32 *)((u8 *)r + 0x4C) = x;
    *(s32 *)((u8 *)r + 0x5C) = y;
    *(s32 *)((u8 *)r + 0x6C) = vx;
    *(s32 *)((u8 *)r + 0x7C) = (vy < 0 ? vy : -vy);
    *(u8 *)((u8 *)r + 0x94) = 0;
    return r;
}
