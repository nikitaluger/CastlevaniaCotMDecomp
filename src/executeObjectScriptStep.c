s32 updateObjectDisplayState(void *, void *);
void syncSpriteToWorldPosition(void *, s32);
s32 checkActorViewBounds(void *, void *);
void sub_080C31E0(void *, void *);

/* Script/step dispatcher for an object: if its target is off-screen run the
 * recovery callback; otherwise, when the current display frame isn't handled,
 * switch to the 0x0866E2D8 step table, advance the script index and the part's
 * step byte, run the new step handler, restore the index, and finally sync the
 * sprite's screen coordinates to the camera. */
/**
 * Runs one step of a generic object's bytecode script using the object command table, then syncs the
 * sprite to the camera. If the target leaves the camera view it dispatches the recovery callback and
 * returns; if the current display frame is unhandled it switches to the object handler table, advances
 * the script index and part step byte, runs the new handler, restores the index, and syncs the sprite
 * coordinates.
 */
void executeObjectScriptStep(void *actor)
{
    u8 *actorBytes = actor;
    s32 sprite = *(s32 *)(actorBytes + 0x38);
    s32 target = *(s32 *)(actorBytes + 0x3C);

    if (checkActorViewBounds(sprite, target) == 1) {
        sub_080C31E0(actor, *(void **)(actorBytes + 0x24));
        return;
    }
    if (updateObjectDisplayState(sprite, target) == 0) {
        int stepByteOffset = 0x18;
        s32 scriptIndex;
        s32 partIndexOffset;

        *(u32 *)(actorBytes + 0x14) = 0x0866E2D8;
        *(u16 *)(actorBytes + 0x22) += 1;
        ((u8 *)(actorBytes + (*(s16 *)(actorBytes + 0x22)) * 2))[0x19]++;
        scriptIndex = *(s16 *)(actorBytes + 0x22);
        partIndexOffset = scriptIndex << 1;
        sub_080C31E0(actor, *(void **)(*(u32 *)(actorBytes + 0x14) + *(u8 *)(actorBytes + stepByteOffset + partIndexOffset) * 4));
        *(u16 *)(actorBytes + 0x22) -= 1;
    }
    syncSpriteToWorldPosition(actor, sprite);
}
