s32 divInt32(s32, s32);

/* Large shared work area; +0x00 is its state word and 0x53C..0x548 a 4-word
 * parameter block for a posted display effect. */
extern u32 gCameraState[];
/* Per-category attribute bits, indexed with (arg4 >> 5). */
extern u32 gEffectCategoryAttributes[];

/* Post a display-effect parameter block into the shared work area: flag the
 * area active, compose its attribute word from the fixed base, the category
 * table entry and the quotient of value/scale (arg3 / (arg4 >> 3)), and store
 * the id, x and y arguments alongside it. */
/**
 * Post a display-effect parameter block into the shared work area: mark the area active, build its
 * attribute word from the fixed base, the category bits and size/width, and store the source,
 * destination, attribute and mode words.
 */
s32 postDisplayEffect(s32 mode, s32 src, s32 dest, s32 size, s32 width) {
    u32 *work;
    u32 attr;
    s32 quotient;

    work = gCameraState;
    work[0] |= 0x20000000;
    attr = 0xA2600000;
    attr |= gEffectCategoryAttributes[width >> 5];
    quotient = divInt32(size, width >> 3);
    attr |= quotient;
    *(u32 *)((u8 *)work + 0x53C) = src;
    *(u32 *)((u8 *)work + 0x540) = dest;
    *(u32 *)((u8 *)work + 0x544) = attr;
    *(u32 *)((u8 *)work + 0x548) = mode;
    return 0;
}
