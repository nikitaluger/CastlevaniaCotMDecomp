extern s32 stepDelayTimer(void *, void *);
extern s32 checkGlobalStateChange(void *, void *, void *);
extern void sub_0806D588(void *, void *);
extern s32 sub_080C31E0(void *, void *);

struct GameState {
    u8 _pad0[0x10];
    u32 field10;
    u8 _pad1[0x14ED - 0x14];
    u8 byte14ED;
    u8 _pad2[0x173A - 0x14EE];
    u8 byte173A;
    u8 _pad3[0x18C2 - 0x173B];
    u16 word18C2;
};
extern struct GameState gMainWorkspace;

/* Updates a spawned projectile effect: honors game-state gates, copies the
 * shared value into it, runs its countdown, tweaks a special-case field, and
 * syncs its offset to the camera; resets graphics on any abort condition. */
/**
 * Updates a spawned projectile effect: skips if a global state change interrupts it, copies the
 * current world frame value into the effect, steps its delay timer (ending the effect if the timer is
 * already spent), applies special sprite offset tweaks for a specific slot mode, syncs the effect
 * position, and ends the effect when certain game states hold.
 */
void updateProjectileEffect(void *entity) {
    void *slot;
    void *slotData;
    void *effectObj;
    struct GameState *gameState;

    slot = *(void **)((u8 *)entity + 0x6C);
    slotData = (u8 *)slot + 4;
    effectObj = *(void **)((u8 *)entity + 0x38);
    if (checkGlobalStateChange(entity, effectObj, slotData) != 0)
        return;
    gameState = &gMainWorkspace;
    *(u16 *)effectObj = gameState->word18C2;
    if (stepDelayTimer((u8 *)slot + 0x20, effectObj) == 0) {
        sub_080C31E0(entity, *(void **)((u8 *)entity + 0x24));
        return;
    }
    if (*(u16 *)((u8 *)slotData + 0x20) == 2) {
        *(u16 *)((u8 *)*(vu32 *)((u8 *)slotData + 0x2C) + 6) = 0xC;
        *(u16 *)((u8 *)*(vu32 *)((u8 *)slotData + 0x2C) + 8) = 0xC;
    }
    sub_0806D588(effectObj, slotData);
    if (gameState->byte173A == 0x1C || (gameState->byte14ED == 0 && gameState->field10 != 0))
        sub_080C31E0(entity, *(void **)((u8 *)entity + 0x24));
}
