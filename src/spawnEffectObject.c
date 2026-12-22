struct HeapGlobals { u8 _0[0x1874]; u32 pool; };
extern struct HeapGlobals gMainWorkspace;

extern void *spawnBudgetedEffect(u32, s32);

/* Allocate a 0x154-byte object from the runtime pool and seed its fields.
 * xFixed/yFixed are 16.16 fixed-point positions, rounded toward +infinity and
 * stored as halfwords at +0x4C/+0x54; the remaining arguments fill +0x5C,
 * +0x6C, +0x7C and +0x84. Returns 0 if the pool cannot supply an object. */
/**
 * Allocates a 0x154-byte effect object from the runtime pool and seeds its position and parameter
 * fields. Fixed-point X/Y are truncated toward zero and stored as halfwords at +0x4C/+0x54, with the
 * remaining arguments at +0x5C, +0x6C, +0x7C and +0x84; returns NULL when the pool cannot supply an
 * object.
 */
void *spawnEffectObject(s32 posX, s32 posY, s32 param5C, s32 param6C, u16 param7C, u16 param84) {
    void *effect;
    s32 xTrunc;
    s32 yTrunc;
    s32 xWord, yWord;

    effect = spawnBudgetedEffect(gMainWorkspace.pool, 0x154);
    if (effect == 0) {
        return 0;
    }

    xTrunc = posX;
    if (xTrunc < 0) {
        xTrunc += 0xFFFF;
    }
    xWord = xTrunc >> 16;
    *(s16 *)((u8 *)effect + 0x4C) = xWord;

    yTrunc = posY;
    if (yTrunc < 0) {
        yTrunc += 0xFFFF;
    }
    yWord = yTrunc >> 16;
    *(s16 *)((u8 *)effect + 0x54) = yWord;

    *(s32 *)((u8 *)effect + 0x5C) = param5C;
    *(s32 *)((u8 *)effect + 0x6C) = param6C;
    *(u16 *)((u8 *)effect + 0x7C) = param7C;
    *(u16 *)((u8 *)effect + 0x84) = param84;

    return effect;
}
