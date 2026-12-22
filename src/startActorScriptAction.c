struct GameTimer { u8 _0[0x1754]; s32 timer; };
extern struct GameTimer gMainWorkspace;
extern s32 gScriptCallbackTable[];

extern void playSound(u16);
extern void setObjectAnimation(void *, void *, s32, s32);
extern void setEffectBehavior(s32, s32);
extern void invokeScriptStep(void *, void *, s32);

/* Start the actor's scripted action: clamp the global timer upward (minimum
 * 0x11), play cue 0x167, start animation 0xF, clear the part field, then clear
 * the current script byte and advance the script step. */
void startActorScriptAction(void *entity) {
    u8 *self = (u8 *)entity;
    void *sprite = *(void **)(self + 0x38);
    u8 *work = *(u8 **)(self + 0x3C);
    u8 *animation = work + 0x34;
    u8 *partSlots = work + 0x48;
    if (gMainWorkspace.timer <= 0x10) {
        gMainWorkspace.timer = 0x11;
    }
    playSound(0x167);
    setObjectAnimation(sprite, animation, 0x0F, 0);
    setEffectBehavior(*(s32 *)(partSlots + 8), 0);
    *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
    {
        s32 *callbackTable = (s32 *)gScriptCallbackTable;
        invokeScriptStep(self + 0x18, self + 0x22, *callbackTable);
    }
}
