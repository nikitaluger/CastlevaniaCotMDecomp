struct S_02025FF0 { u8 _0x000[0x1870]; u32 parent; };
extern struct S_02025FF0 gMainWorkspace;

void *spawnBudgetedEffect(u32, s32);

/* Spawn a type-0xB5 child of the object stored in gMainWorkspace, then seed it from
 * a 16.16-fixed-point position (rounded toward zero) and five caller values.
 * Returns NULL when no object slot is free. */
/**
 * Spawns a budgeted child object of the main workspace's parent, converts the 16.16 fixed-point x/y
 * position to integers and stores it together with five configuration values into the new object's
 * fields. Returns the object, or NULL when the spawn budget is exhausted.
 */
void *spawnPositionedObject(s32 x, s32 y, u16 param0, u16 param1, s32 param2, u16 param3, u16 param4)
{
    void *child;
    s32 xFixed, yFixed;
    s32 xPos, yPos;

    child = spawnBudgetedEffect(gMainWorkspace.parent, 0xB5);
    if (child == 0) return 0;

    xFixed = x;
    if (xFixed < 0) xFixed += 0xFFFF;
    xPos = xFixed >> 16;
    *(s16 *)((u8 *)child + 0x4C) = xPos;

    yFixed = y;
    if (yFixed < 0) yFixed += 0xFFFF;
    yPos = yFixed >> 16;
    *(s16 *)((u8 *)child + 0x54) = yPos;

    *(u16 *)((u8 *)child + 0x5C) = param0;
    *(u16 *)((u8 *)child + 0x64) = param1;
    *(s32 *)((u8 *)child + 0x6C) = param2;
    *(u16 *)((u8 *)child + 0x7C) = param3;
    *(u16 *)((u8 *)child + 0x8C) = param4;

    return child;
}
