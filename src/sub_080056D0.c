extern u8 *gSpriteCursorAPtr;
extern u8 *gSpriteCursorBPtr;

s32 sub_080056D0(s32 a0, s32 a1)
{
    s32 dx = a0 - *(s32 *)gSpriteCursorAPtr;
    s32 dy;
    s32 x;
    s32 y;

    if (dx < 0)
        dx += 0xFFFF;

    x = dx >> 16;

    dy = a1 - *(s32 *)gSpriteCursorBPtr;

    if (dy < 0)
        dy += 0xFFFF;

    y = dy >> 16;

    if ((u32)(x + 0x3F) > 0x16E)
        return 0;

    if (y <= -0x40)
        return 0;

    if (y > 0xDF)
        return 0;

    return 1;
}
