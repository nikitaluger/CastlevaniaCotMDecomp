extern void stepDelayTimer(s32, s32);
extern void startEffectTimer(s32, s32, s32);
extern void invokeScriptStep(void *, void *, s32);
extern s32 gScriptCallbackTable[];
extern u8 gMainWorkspace[];

/* Tick a mover's attached animation: when the global mode word at +0x1C is 1,
 * start the sub-script at mover+0x20 on animation data 0x08502D50 and switch
 * the mode word to 0x10, advancing the outer script; then step the sub-script
 * and copy the mover's world position into the sprite's screen position. */
void updateMoverAnimationAlt(void *entity) {
    u8 *self = (u8 *)entity;
    u8 *mover = *(u8 **)(self + 0x6C);
    u8 *worldPosition = mover + 4;
    s32 sprite = *(s32 *)(self + 0x38);
    u8 *gameState = gMainWorkspace;
    s32 *callbackTable;
    if (*(s32 *)(gameState + 0x1C) == 1) {
        startEffectTimer((s32)(mover + 0x20), 0, (s32)0x08502D50);
        *(s32 *)(gameState + 0x1C) = 0x10;
        *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
        callbackTable = (s32 *)gScriptCallbackTable;
        invokeScriptStep(self + 0x18, self + 0x22, *callbackTable);
    }
    stepDelayTimer((s32)(mover + 0x20), sprite);
    setSpriteScreenPosition(sprite, (void *)worldPosition);
}
