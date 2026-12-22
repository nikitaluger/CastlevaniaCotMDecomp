s32 updateObjectDisplayState(void *, void *);
void syncSpriteToWorldPosition(void *, s32);
s32 checkActorViewBounds(void *, void *);
void sub_080C31E0(void *, void *);

/* Script/step dispatcher for an object: if its target is off-screen run the
 * recovery callback; otherwise, when the current display frame isn't handled,
 * switch to the 0x0866E2E4 step table, advance the script index and the part's
 * step byte, run the new step handler, restore the index, and finally sync the
 * sprite's screen coordinates to the camera. */
/**
 * Per-frame update of a scripted object: when its target leaves the view, runs the target's recovery
 * callback; otherwise updates the sprite's display state and, if that frame was not handled, runs the
 * next step handler from the object's step table, then syncs the sprite to the camera.
 */
void updateObjectScriptStep(void *arg0)
{
    u8 *object = arg0;
    s32 sprite = *(s32 *)(object + 0x38);
    s32 target = *(s32 *)(object + 0x3C);

    if (checkActorViewBounds(sprite, target) == 1) {
        sub_080C31E0(arg0, *(void **)(object + 0x24));
        return;
    }
    if (updateObjectDisplayState(sprite, target) == 0) {
        int partsOffset = 0x18;
        s32 partIndex;
        s32 partOffset;

        *(u32 *)(object + 0x14) = 0x0866E2E4;
        *(u16 *)(object + 0x22) += 1;
        ((u8 *)(object + (*(s16 *)(object + 0x22)) * 2))[0x19]++;
        partIndex = *(s16 *)(object + 0x22);
        partOffset = partIndex << 1;
        sub_080C31E0(arg0, *(void **)(*(u32 *)(object + 0x14) + *(u8 *)(object + partsOffset + partOffset) * 4));
        *(u16 *)(object + 0x22) -= 1;
    }
    syncSpriteToWorldPosition(arg0, sprite);
}
