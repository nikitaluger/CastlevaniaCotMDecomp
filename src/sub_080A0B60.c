void advanceAnimTrack(void *, void *);
s32 objectWithinFocusRadius(void *, s32);
void updateSpriteFacingByDistance(void *, void *);
void invokeScriptStep(void *, void *, s32);

struct S_02025FF0_3C {
    u8 pad[0x3C];
    u16 globalFlag;
};
extern struct S_02025FF0_3C gMainWorkspace;

/* Actor step: advance the animator script and aim the sprite, then, while a
 * global flag is set, reset the script step and dispatch the handler when the
 * actor is near the player or its wake flag (bit 1) is set. */
void sub_080A0B60(void *actor) {
    void *sprite = *(void **)((u8 *)actor + 0x38);
    void *work = *(void **)((u8 *)actor + 0x3C);
    s32 *handlerTable;

    advanceAnimTrack(sprite, (u8 *)work + 0x34);
    updateSpriteFacingByDistance(sprite, work);
    if (gMainWorkspace.globalFlag != 0) {
        if (objectWithinFocusRadius(work, 0x600000) != 0 || (*(u16 *)work & 2)) {
            s32 idx = *(s16 *)((u8 *)actor + 0x22);
            *(u8 *)((u8 *)actor + idx * 2 + 0x19) = 0;
            handlerTable = (s32 *)0x08671BB0;
            invokeScriptStep((u8 *)actor + 0x18, (u8 *)actor + 0x22, *handlerTable);
        }
    }
}
