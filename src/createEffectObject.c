struct HeapGlobals { u8 _0[0x1874]; u32 pool; };
extern struct HeapGlobals gMainWorkspace;

extern void *spawnBudgetedEffect(u32, s32);

/* Allocate a 0x162-byte object from the runtime pool and seed its fields.
 * xFixed/yFixed are 16.16 fixed-point positions, rounded toward +infinity and
 * stored as halfwords at +0x4C/+0x54; the remaining arguments fill +0x5C,
 * +0x6C, +0x7C and +0x84. Returns 0 if the pool cannot supply an object. */
/**
 * Allocates a 0x162-byte effect object from the runtime pool and seeds it: converts the 16.16
 * fixed-point X/Y positions to integers stored at +0x4C/+0x54 and fills the parameter fields at +0x5C,
 * +0x6C, +0x7C and +0x84. Returns the new object, or 0 when the pool is exhausted.
 */
void *createEffectObject(s32 xFixed, s32 yFixed, s32 value5C, s32 value6C, u16 value7C, u16 value84) {
    void *obj;
    s32 xFixedAdjusted;
    s32 yFixedAdjusted;
    s32 xWord, yWord;

    obj = spawnBudgetedEffect(gMainWorkspace.pool, 0x162);
    if (obj == 0) {
        return 0;
    }

    xFixedAdjusted = xFixed;
    if (xFixedAdjusted < 0) {
        xFixedAdjusted += 0xFFFF;
    }
    xWord = xFixedAdjusted >> 16;
    *(s16 *)((u8 *)obj + 0x4C) = xWord;

    yFixedAdjusted = yFixed;
    if (yFixedAdjusted < 0) {
        yFixedAdjusted += 0xFFFF;
    }
    yWord = yFixedAdjusted >> 16;
    *(s16 *)((u8 *)obj + 0x54) = yWord;

    *(s32 *)((u8 *)obj + 0x5C) = value5C;
    *(s32 *)((u8 *)obj + 0x6C) = value6C;
    *(u16 *)((u8 *)obj + 0x7C) = value7C;
    *(u16 *)((u8 *)obj + 0x84) = value84;

    return obj;
}
