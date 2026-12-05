extern u32 gScriptCmdCallbackTable;

/* Global run state: offsets are the fields this entity system reads. */
struct GameState {
    u8 _0[0x10];
    s32 f10;
    u8 _14[0x14ED - 0x14];
    u8 f14ED;
    u8 _14EE[0x1510 - 0x14EE];
    u8 f1510;
    u8 _1511[0x173A - 0x1511];
    u8 f173A;
    u8 _173B[0x18C2 - 0x173B];
    u16 f18C2;
};
extern struct GameState gMainWorkspace;
extern s32 stepDelayTimer(s32, void *);
extern s32 applyAreaSpecialBehavior(void *, void *, void *);
extern void setSpriteScreenPosition(void *, void *);
extern void _call_via_r1(void *, s32);
extern void startScriptStep(void *, void *, s32);

/* Timed entity-motion update: apply the area's special-motion rules, count down
 * the per-move timer, fire the script callback when it expires, then snap the
 * sprite and run the entity handler if the global state ends the move. */
void updateActorMotion(void *actor) {
    void *moveData;
    void *work;
    void *sprite;
    s32 countdown;
    struct GameState *workspace;
    u32 *callbackTable;

    moveData = *(void **)((u8 *)actor + 0x6C);
    work = (void *)((u8 *)moveData + 4);
    sprite = *(void **)((u8 *)actor + 0x38);
    if (applyAreaSpecialBehavior(actor, sprite, work) > 0) {
        _call_via_r1(actor, *(s32 *)((u8 *)actor + 0x24));
        return;
    }
    workspace = &gMainWorkspace;
    *(u16 *)sprite = workspace->f18C2;
    countdown = *(s32 *)((u8 *)work + 0x10) - 1;
    *(s32 *)((u8 *)work + 0x10) = countdown;
    if (countdown == 0) {
        countdown = 0xFFFD0000;
        *(s32 *)((u8 *)work + 8) = countdown;
        *(s32 *)((u8 *)work + 0x0C) = 0x80000;
        *(s8 *)((u8 *)*(void **)((u8 *)work + 0x2C) + 1) = (s8)(1 & workspace->f1510);
        *(s8 *)((u8 *)*(void **)((u8 *)work + 0x30) + 1) = (s8)(1 & workspace->f1510);
        *(s8 *)((u8 *)*(void **)((u8 *)work + 0x34) + 1) = (s8)(1 & workspace->f1510);
        *((u8 *)actor + ((*(s16 *)((u8 *)actor + 0x22)) * 2) + 0x19) = 0;
        callbackTable = &gScriptCmdCallbackTable;
        startScriptStep((u8 *)actor + 0x18, (u8 *)actor + 0x22, *callbackTable);
    }
    stepDelayTimer((s32)moveData + 0x20, sprite);
    setSpriteScreenPosition(sprite, work);
    if (workspace->f173A == 0x1C || (workspace->f14ED == 0 && workspace->f10 != 0)) {
        _call_via_r1(actor, *(s32 *)((u8 *)actor + 0x24));
    }
}
