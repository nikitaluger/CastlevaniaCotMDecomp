s32 updateObjectDisplayState(void *, void *);
void syncSpriteToWorldPosition(void *, s32);
s32 checkActorViewBounds(void *, void *);
void sub_080C31E0(void *, void *);

/* Per-step update for a scripted object: if it has left the view, switch it to
 * its next script state; otherwise, when its display state does not own the
 * frame, switch to the 0x0866FF28 step table, advance the script index and the
 * step's phase byte, run the new step handler and restore the index. Finally
 * re-sync the sprite's screen coordinates to the camera. */
/**
 * Per-step update for a scripted object: if it leaves the view it switches to its next script state;
 * otherwise, unless the display state owns the frame, it installs the step table, advances the script
 * index and phase byte, runs the new handler and restores the index. Finally it re-syncs the sprite to
 * the camera.
 */
void runObjectScriptAndSyncSprite(void *entity)
{
    u8 *object = entity;
    s32 sprite = *(s32 *)(object + 0x38);
    s32 work = *(s32 *)(object + 0x3C);

    if (checkActorViewBounds(sprite, work) == 1) {
        sub_080C31E0(entity, *(void **)(object + 0x24));
        return;
    }
    if (updateObjectDisplayState(sprite, work) == 0) {
        int scriptBase = 0x18;
        s32 stepIndex;
        s32 stepOffset;

        *(u32 *)(object + 0x14) = 0x0866FF28;
        *(u16 *)(object + 0x22) += 1;
        ((u8 *)(object + (*(s16 *)(object + 0x22)) * 2))[0x19]++;
        stepIndex = *(s16 *)(object + 0x22);
        stepOffset = stepIndex << 1;
        sub_080C31E0(entity, *(void **)(*(u32 *)(object + 0x14) + *(u8 *)(object + scriptBase + stepOffset) * 4));
        *(u16 *)(object + 0x22) -= 1;
    }
    syncSpriteToWorldPosition(entity, sprite);
}
