struct S_02025FF0_1870 {
    u8 _0x000[0x1870];
    u32 parent;
};
extern struct S_02025FF0_1870 gMainWorkspace;

void *spawnBudgetedEffect(u32, s32);

/* Spawn a 0x104-byte pooled object at a 16.16 fixed-point position, storing an
 * owner value at 0x8C and a u16 setup parameter at 0x64. */
/**
 * Spawn a 0x104-byte pooled object at a 16.16 fixed-point position, storing an owner value at 0x8C and
 * a u16 setup parameter at 0x64; returns the object or NULL when the pool is exhausted.
 */
void *createPositionedObject(s32 owner, s32 xFixed, s32 yFixed, u16 setupParam)
{
    void *object;
    s32 xScaled;
    s32 yScaled;
    s32 position;

    object = spawnBudgetedEffect(gMainWorkspace.parent, 0x104);
    if (object == 0) {
        return 0;
    }

    xScaled = xFixed;
    if (xScaled < 0) {
        xScaled += 0xFFFF;
    }
    position = xScaled >> 16;
    *(s16 *)((u8 *)object + 0x4C) = position;

    yScaled = yFixed;
    if (yScaled < 0) {
        yScaled += 0xFFFF;
    }
    position = yScaled >> 16;
    *(s16 *)((u8 *)object + 0x54) = position;

    *(s16 *)((u8 *)object + 0x5C) = 0;
    *(u16 *)((u8 *)object + 0x64) = setupParam;
    *(u32 *)((u8 *)object + 0x8C) = owner;

    return object;
}
