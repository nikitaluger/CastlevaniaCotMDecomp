s32 updateObjectDisplayState(void *, void *);
void syncSpriteToWorldPosition(void *, void *);
s32 sub_080C31E0(s32, s32);

/* Actor update for a follower: copy the parent object's position and X-flip flag into
 * its own work/sprite, apply the display state, dispatch the next handler from a
 * temporary table, then refresh the screen coordinates. */
/**
 * Follower actor update: copy parent position and X-flip into own work/sprite, apply display state,
 * temporarily dispatch next script handler from table 0x086702D0, then sync sprite to world position.
 */
void updateFollowerActorAndDispatchScript(void *entity) {
    void *sprite;
    void *work;
    void *parent;
    void *parentWork;
    sprite = *(void **)((u8 *)entity + 0x38);
    work = *(void **)((u8 *)entity + 0x3C);
    parent = *(void **)((u8 *)entity + 0x28);
    parentWork = *(void **)((u8 *)parent + 0x3C);
    *(u32 *)((u8 *)work + 8) = *(u32 *)((u8 *)parentWork + 8);
    *(u32 *)((u8 *)work + 0xC) = *(u32 *)((u8 *)parentWork + 0xC);
    if (*(u16 *)((u8 *)*(void **)((u8 *)parent + 0x38) + 2) & 0x10) {
        s32 flipFlags = 0x10 | *(u16 *)((u8 *)sprite + 2);
        *(u16 *)((u8 *)sprite + 2) = flipFlags;
    } else {
        *(u16 *)((u8 *)sprite + 2) &= 0xFFEF;
    }
    if (updateObjectDisplayState(sprite, work) == 0) {
        u8 *scriptPtr;
        u8 stepCommand;
        u32 handlerTable;
        s32 stepOffset;
        *(u32 *)((u8 *)entity + 0x14) = 0x086702D0;
        *(u16 *)((u8 *)entity + 0x22) = *(u16 *)((u8 *)entity + 0x22) + 1;
        {
            u8 *stepFlagPtr;
            stepFlagPtr = (u8 *)((u32)(*(s16 *)((u8 *)entity + 0x22)) * 2 + (u32)entity);
            *(u8 *)(stepFlagPtr + 0x19) = *(u8 *)(stepFlagPtr + 0x19) + 1;
        }
        stepOffset = (s32)(s16)(*(s16 *)((u8 *)entity + 0x22)) * 2;
        scriptPtr = (u8 *)entity;
        scriptPtr += 0x18;
        scriptPtr += stepOffset;
        stepCommand = *scriptPtr;
        handlerTable = *(u32 *)((u8 *)entity + 0x14);
        sub_080C31E0((s32)entity, *(s32 *)((u32)(stepCommand * 4) + handlerTable));
        *(u16 *)((u8 *)entity + 0x22) = *(u16 *)((u8 *)entity + 0x22) - 1;
    }
    syncSpriteToWorldPosition(entity, sprite);
}
