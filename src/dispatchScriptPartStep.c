s32 updateObjectDisplayState(void *, void *);
void syncSpriteToWorldPosition(void *, s32);
s32 checkActorViewBounds(void *, void *);
void sub_080C31E0(void *, void *);

/* Script/step dispatcher for an object: if its target is off-screen run the
 * recovery callback; otherwise, when the current display frame isn't handled,
 * switch to the 0x0866E40C step table, advance the script index and the part's
 * step byte, run the new step handler, restore the index, and finally sync the
 * sprite's screen coordinates to the camera. */
/**
 * Per-frame dispatcher for a scripted entity: if its target is off-screen it runs the recovery
 * callback, otherwise it updates the sprite display state and, when that frame was not handled,
 * advances the script index and the part's step byte and runs the next handler from the entity's step
 * table; finally it syncs the sprite to the camera.
 */
void dispatchScriptPartStep(void *arg0)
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

        *(u32 *)(object + 0x14) = 0x0866E40C;
        *(u16 *)(object + 0x22) += 1;
        ((u8 *)(object + (*(s16 *)(object + 0x22)) * 2))[0x19]++;
        partIndex = *(s16 *)(object + 0x22);
        partOffset = partIndex << 1;
        sub_080C31E0(arg0, *(void **)(*(u32 *)(object + 0x14) + *(u8 *)(object + partsOffset + partOffset) * 4));
        *(u16 *)(object + 0x22) -= 1;
    }
    syncSpriteToWorldPosition(arg0, sprite);
}
