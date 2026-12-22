struct S_02025FF0 { u8 _0x000[0x1870]; u32 v; };
extern struct S_02025FF0 gMainWorkspace;
extern void *spawnBudgetedEffect(s32, s32);

/** Spawns a result object for the owner, converts the fixed-point X/Y position
 *  to cell coordinates, fills in the slot, variant and owner fields, and
 *  registers the object in the owner's slot array. Returns the object, or
 *  NULL when the spawn fails. */
void *spawnRegisteredResult(void *owner, s32 x, s32 y, u16 slot, u16 variant)
{
    void *result = spawnBudgetedEffect(gMainWorkspace.v, 0x91);
    s32 xCell, yCell, slotOffset;
    u8 *writePtr, *resultArray;

    if (result == NULL) return NULL;

    xCell = x;
    if (xCell < 0) xCell += 0xFFFF;
    xCell >>= 16;
    *(s16 *)((u8 *)result + 0x4C) = xCell;

    yCell = y;
    if (yCell < 0) yCell += 0xFFFF;
    xCell = yCell >> 16;
    writePtr = (u8 *)result + 0x54;
    *(s16 *)writePtr = xCell;
    writePtr += 8;
    *(u16 *)writePtr = slot;
    writePtr += 8;
    *(u16 *)writePtr = variant;
    writePtr += 0x28;
    *(void **)writePtr = owner;

    resultArray = *(u8 **)((u8 *)owner + 0x3C);
    slotOffset = (s16)slot * 4;
    resultArray += 0x80;
    resultArray += slotOffset;
    *(void **)resultArray = result;
    return result;
}
