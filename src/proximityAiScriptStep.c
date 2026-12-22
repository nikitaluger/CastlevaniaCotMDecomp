extern void setObjectAnimationFrame(void *, void *, s32, s32);
extern s64 isPlayerInEntityZone(void *);
extern void invokeScriptStep(void *, void *, u32);
extern s32 gScriptCallbackTable[];
extern struct GameState { u8 _0[0x3C]; u16 mode; } gMainWorkspace;
extern struct FrameEntry { s16 frame; s16 pad; } D_08100684[];

/* AI script step: clear the sprite highlight, then, only while the game mode is
 * not 2, the work state word is not 0x2000 and the player is out of range, set
 * an animation frame from D_08100684, mark the work state and advance the script. */
/**
 * Runs one step of a proximity-triggered AI script: clears the sprite highlight bit and, unless the
 * game mode is 2, the work state is 0x2000 or the player is in range, applies the next animation
 * frame, arms the work state and dispatches the current script callback.
 */
void proximityAiScriptStep(void *actor) {
    u8 *sprite;
    u8 *params;
    u8 *animState;
    u32 *stepCallbacks;
    u32 zero;

    sprite = *(u8 **)((u8 *)actor + 0x38);
    params = *(u8 **)((u8 *)actor + 0x3C);
    animState = params + 0x1C;
    *(u8 *)(sprite + 0x2A) &= 0xBF;
    if (gMainWorkspace.mode == 2) return;
    if (*(u16 *)(*(u8 **)(params + 0x18)) == 0x2000) return;
    if ((s32)isPlayerInEntityZone(actor) != 0) return;
    setObjectAnimationFrame(sprite, animState, D_08100684[*(u32 *)params].frame, 0);
    zero = 0;
    *(u16 *)(params + 0x16) = 1;
    *(u8 *)(*(u8 **)(params + 4) + 1) = 7;
    *(u8 *)((u8 *)((u32)(*(s16 *)((u8 *)actor + 0x22)) * 2 + (u32)actor) + 0x19) = zero;
    stepCallbacks = (u32 *)0x08671BB0;
    invokeScriptStep((u8 *)actor + 0x18, (u8 *)actor + 0x22, *stepCallbacks);
}
