extern u8 gSpriteKindTable[];
struct KindEnt20 { u16 f0; u16 f2; u16 f4; s16 f6; u8 _8[12]; };

u32 sub_08013470(u8 *dst, u8 *src)
{
    u8 *p;
    
    u32 a;
    u32 b;
    s32 delta;

    p = (u8 *)hitTestEntities(src);
    if (p == NULL) {
        return 0;
    }
    if (*(u16 *)(src + 4) & 0x100) {
        *(u16 *)dst |= 0x10;
        return (u32)p;
    }
    a = *(u16 *)(p + 4) & 0xF;
    b = *(u16 *)(src + 4) & 0xF;
    if (a == b) {
u8 *kindTable;

        kindTable = (u8 *)gSpriteKindTable;
        delta = (*(s16 *)(p + 0x0E) - ((struct KindEnt20 *)kindTable)[*(s16 *)(dst + 0x1C)].f6) / 2;
    } else {
u8 *kindTable;

        kindTable = (u8 *)gSpriteKindTable;
        delta = *(s16 *)(p + 0x0E) - ((struct KindEnt20 *)kindTable)[*(s16 *)(dst + 0x1C)].f6;
    }
    if (delta <= 0) {
        delta = 1;
    }
    *(u32 *)(dst + 0x18) = *(u32 *)(dst + 0x18) - delta;
    if (*(u32 *)(dst + 0x18) > 0) {
        *(u16 *)dst |= 2;
    } else if (a == 2) {
        if (!((*(u16 *)dst & 0xC) != 0 || b == 2)) {
            *(u32 *)(dst + 0x18) = 1;
            *(u16 *)dst |= 4;
        } else {
            *(u32 *)(dst + 0x18) = 0;
            *(u16 *)dst |= 1;
        }
    } else if (a == 5) {
        if (!((*(u16 *)dst & 0xC) != 0 || b == 5)) {
            *(u32 *)(dst + 0x18) = 1;
            *(u16 *)dst |= 8;
        } else {
            *(u32 *)(dst + 0x18) = 0;
            *(u16 *)dst |= 1;
        }
    } else {
        *(u32 *)(dst + 0x18) = 0;
        *(u16 *)dst |= 1;
    }
    return (u32)p;
}
