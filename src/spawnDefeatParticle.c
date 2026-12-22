extern void *spawnBudgetedEffect(s32, s32);

struct ObjectPool { u8 _p[0x1870]; u32 pool; };
extern struct ObjectPool gMainWorkspace;

/* The spawned effect object, as far as this function initialises it: a screen
 * position at 0x4C/0x54 and three effect parameters. */
struct SpawnedEffect {
    u8 _0[0x4C];
    s16 screenX;   /* 0x4C */
    u8 _4E[6];
    s16 screenY;   /* 0x54 */
    u8 _56[6];
    u16 param5C;   /* 0x5C */
    u8 _5E[0xE];
    s32 param6C;   /* 0x6C */
    u8 _70[0xC];
    u16 param7C;   /* 0x7C */
};

/**
 * Spawns the defeat particle (effect kind 0xAB) from the main workspace object
 * pool and initialises it: the two 16.16 fixed-point coordinates are truncated
 * toward zero into screen-space halfwords at +0x4C/+0x54, and a flag plus two
 * extra parameters are stored at +0x5C/+0x6C/+0x7C. Returns the new object, or
 * 0 when the pool has no free slot.
 */
void *spawnDefeatParticle(s32 xFixed, s32 yFixed, u16 flag, s32 param6C, u16 param7C) {
    struct SpawnedEffect *object;
    s32 xVal, yVal;
    s32 xInt, yInt;
    object = spawnBudgetedEffect(gMainWorkspace.pool, 0xAB);
    if (object == 0) return 0;
    xVal = xFixed;
    if (xVal < 0) xVal += FIXED_TRUNC_BIAS;
    xInt = xVal >> 16;
    object->screenX = xInt;
    yVal = yFixed;
    if (yVal < 0) yVal += FIXED_TRUNC_BIAS;
    yInt = yVal >> 16;
    object->screenY = yInt;
    object->param5C = flag;
    object->param6C = param6C;
    object->param7C = param7C;
    return object;
}
