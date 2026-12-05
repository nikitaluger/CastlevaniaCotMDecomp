
struct S61D74 { u8 pad[0xB0]; u32 bits[4]; };
extern struct S61D74 gGameStatus;
s32 sub_08061D74(u32 arg0) {
    u32 *base = (u32 *)&gGameStatus;
    u32 mask = (u32)1 << (arg0 & 0x1F);
    u32 idx = arg0 >> 5;
    u32 off;
    off = idx << 2;
    base = (u32 *)((u8 *)base + 0xB0);
    if (*(u32 *)((u8 *)base + off) & mask)
        return 1;
    return 0;
}
