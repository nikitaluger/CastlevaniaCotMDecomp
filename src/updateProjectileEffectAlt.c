struct EffectSlot {
    u8 _0[0x20];
    u16 mode;
    u8 _22[0x2C - 0x22];
    u8 *volatile object;
};
struct EffectActor {
    u8 _0x000[0x24];
    void (*updateHandler)(void *);
    u8 _0x028[0x38 - 0x28];
    u16 *sprite;
    u8 _0x03C[0x6C - 0x3C];
    u8 *slot;
};
struct MainWorkspace {
    u8 _0x000[0x10];
    u32 field10;
    u8 _0x014[0x14ED - 0x14];
    u8 field14ED;
    u8 _0x4EE[0x173A - 0x14EE];
    u8 field173A;
    u8 _0x73B[0x18C2 - 0x173B];
    u16 spriteIndex;
};
extern struct MainWorkspace gMainWorkspace;

extern s32 checkGlobalStateChange(void *, u16 *, void *);
extern s32 stepDelayTimer(void *, u16 *);
extern void setSpriteScreenPosition(u16 *, void *);
extern void sub_080C31E0(void *, void *);

/**
 * Per-frame update of a projectile effect: aborts while the game is paused or
 * leaving, copies the shared sprite index in, steps the effect's delay timer
 * (ending it when spent), tweaks the sprite offsets in slot mode 2, syncs the
 * sprite position, and ends the effect when the script or state says so.
 */
void updateProjectileEffectAlt(struct EffectActor *actor) {
    u8 *slot = actor->slot;
    struct EffectSlot *slotData = (struct EffectSlot *)(slot + 4);
    u16 *sprite = actor->sprite;
    if (checkGlobalStateChange(actor, sprite, slotData) == 0) {
        struct MainWorkspace *gameState = &gMainWorkspace;
        *sprite = gameState->spriteIndex;
        if (stepDelayTimer(slot + 0x20, sprite) == 0) {
            sub_080C31E0(actor, actor->updateHandler);
            return;
        }
        if (slotData->mode == 2) {
            *(u16 *)((u8 *)slotData->object + 6) = 8;
            *(u16 *)((u8 *)slotData->object + 8) = 8;
        }
        setSpriteScreenPosition(sprite, slotData);
        if (gameState->field173A == 0x1C || (gameState->field14ED == 0 && gameState->field10 != 0)) {
            sub_080C31E0(actor, actor->updateHandler);
        }
    }
}
