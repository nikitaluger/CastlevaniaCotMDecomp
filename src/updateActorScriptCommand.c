struct GameState {
    u8 _0[0x10];
    u32 scriptId;
    u32 state;
    u8 _1[4];
    u32 subState;
    u8 _2[0x1824];
    u32 flags;
};
extern struct GameState gMainWorkspace;
extern u32 gScriptCallbackTable[];

extern void startEffectTimer(void *, s32, void *);
extern void stepDelayTimer(void *, void *);
extern void invokeScriptStep(void *, void *, s32);

/* Per-frame script command for a scripted actor. When the global scene state
 * is 0x1A it starts the actor's graphics-load timer with table 0x08500D6C,
 * marks the scene sub-state as 2, steps the timer against the sprite, clears
 * the current script step byte and runs the next callback. Every frame it also
 * aligns the sprite with the actor's sub-object position. */
void updateActorScriptCommand(void *entity) {
    u8 *self = (u8 *)entity;
    u8 *subObj = *(u8 **)(self + 0x6C);
    u8 *position = subObj + 4;
    void *sprite = *(void **)(self + 0x38);

    if (gMainWorkspace.state == 0x1A) {
        void *timer = subObj + 0x20;
        s32 *cbTable;
        startEffectTimer(timer, 0, (void *)0x08500D6C);
        gMainWorkspace.subState = 2;
        stepDelayTimer(timer, sprite);
        *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
        cbTable = (s32 *)gScriptCallbackTable;
        invokeScriptStep(self + 0x18, self + 0x22, *cbTable);
    }
    setSpriteScreenPosition(sprite, (void *)position);
}
