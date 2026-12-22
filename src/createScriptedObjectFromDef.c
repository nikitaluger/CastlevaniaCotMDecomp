extern u32 gMainWorkspace;
extern u8 gObjectDefTable[];       /* 5-byte parameter records, indexed by definition ID */
void *sub_080014D0(s32, s32);

/* Spawns a scripted object (kind 0x205) from a definition ID: copies the
 * definition's 5 parameter bytes plus the spawn coordinates and variant into
 * the new object, links it under the current game-state parent, and returns
 * 1 on success or 0 if the definition ID is out of range or allocation fails. */
s32 createScriptedObjectFromDef(s32 spawnX, s32 spawnY, u32 defId, u8 variant)
{
    u8 *obj;
    u32 *gameState;
    s32 parent;
    u32 defOffset;
    s32 paramByte;
    s32 paramByte2;

    if (defId <= 0x270F) {
        gameState = &gMainWorkspace;
        parent = *(s32 *)((u8 *)gameState + 0x1878);
        obj = sub_080014D0(parent, 0x205);
        if (obj != NULL) {
            *(s32 *)(obj + 0x4C) = spawnX;
            *(s32 *)(obj + 0x5C) = spawnY;
            obj[0x6C] = variant;
            *(s32 *)(obj + 0x7C) = defId;
            paramByte = gObjectDefTable[defId * 5];       *(obj + 0x74) = paramByte;
            defOffset = defId * 5;
            paramByte = (gObjectDefTable + 4)[defOffset];     *(obj + 0x8C) = paramByte;
            paramByte = (gObjectDefTable + 3)[defOffset];     *(obj + 0x90) = paramByte;
            paramByte = (gObjectDefTable + 2)[defOffset];     *(obj + 0x94) = paramByte;
            paramByte2 = (gObjectDefTable + 1)[defOffset];    *(obj + 0x98) = paramByte2;
            return 1;
        }
    }
    return 0;
}
