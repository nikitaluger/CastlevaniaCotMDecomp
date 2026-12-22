s32 updateObjectDisplayState(void *, void *);
void syncSpriteToWorldPosition(void *, void *);
s32 sub_080C31E0(s32, s32);

/* When the work state's timed display does not handle this frame, advance the
 * script step. Then position the work relative to the linked object, mirroring
 * its X flip, and apply the camera-relative offset. */
/**
 * Advances a scripted object's follow-parent step: when the timed display handler is idle it bumps the
 * script step and dispatches the next action handler, then keeps the object's sprite positioned
 * relative to its linked parent (mirroring the parent's X flip) and syncs it to the world.
 */
void updateParentFollowScript(u8 *self) {
    u8 *sprite = *(u8 **)(self + 0x38);
    u8 *workState = *(u8 **)(self + 0x3C);
    u8 *parentWorkState = *(u8 **)(*(u8 **)(self + 0x28) + 0x3C);
    s32 actionOffset;
    u8 *actionTable;
    u32 actionIndex;

    if (updateObjectDisplayState(sprite, workState) == 0) {
        u8 *actionEntry;
        *(u32 *)(self + 0x14) = 0x08670200;
        *(u16 *)(self + 0x22) = *(u16 *)(self + 0x22) + 1;
        actionEntry = (u8 *)((u32)(*(s16 *)(self + 0x22)) * 2 + (u32)self);
        *(u8 *)(actionEntry + 0x19) = *(u8 *)(actionEntry + 0x19) + 1;
        actionOffset = *(s16 *)(self + 0x22) * 2;
        actionTable = self;
        actionTable += 0x18;
        actionIndex = *(u8 *)((u32)actionTable + (u32)actionOffset);
        sub_080C31E0((s32)self, *(u32 *)(*(u32 *)(self + 0x14) + actionIndex * 4));
        *(u16 *)(self + 0x22) = *(u16 *)(self + 0x22) - 1;
    }
    {
        s32 linkedX = *(s32 *)(parentWorkState + 0x08);
        u8 *parent = *(u8 **)(self + 0x28);
        u32 xFlip = *(u16 *)(*(u8 **)(parent + 0x38) + 2) & 0x10;
        if (xFlip)
            *(s32 *)(workState + 0x08) = linkedX + 0x240000;
        else
            *(s32 *)(workState + 0x08) = linkedX + (s32)0xFFDC0000;
        *(s32 *)(workState + 0x0C) = *(s32 *)(parentWorkState + 0x0C) + (s32)0xFFFC0000;
    }
    syncSpriteToWorldPosition(self, sprite);
}
