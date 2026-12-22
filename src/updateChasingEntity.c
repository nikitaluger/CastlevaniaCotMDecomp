extern void stepAnimationTrack(void *, void *);
extern void sub_08014460(void *);
extern s32 getAngleFromDelta(s32, s32);
extern void setPolarOffset(void *, s32, s32);
extern void invokeScriptStep(void *, void *, void *);
extern void *gScriptCallbackTable;

/* Large runtime state block (BSS): holds the player/target position near its end. */
struct GameGlobals { u8 _0[0x174C]; u32 playerX; u32 playerY; };
extern struct GameGlobals gMainWorkspace;

/* Per-entity motion state reached through the +0x3C pointer. */
struct MotionState {
    u8 _0[8];
    u32 posX;       /* 0x08 */
    u32 posY;       /* 0x0C */
    u8 _10[0x18];
    u8 *subState;   /* 0x28 */
    u8 _2C[8];
    u8 status;      /* 0x34, tested against bit 2 */
};

/* One slot of the per-entity array indexed by the +0x22 halfword. */
struct SlotState { u8 _0[0x18]; u8 f18; u8 timer; };

/* An entity that owns a motion state and a slot index. */
struct EntityObj {
    u8 _0[0x22];
    s16 slotIndex;
    u8 _24[0x14];
    u32 animHandle;
    struct MotionState *state;
};

/** Advances a chasing entity: refreshes its animation/status, relinks it into
 *  the active list, sets sub-state bytes, aims its motion at the player,
 *  resets its slot timer, then dispatches the callback from the pointer
 *  table. */
void updateChasingEntity(struct EntityObj *entity) {
    struct MotionState *state;
    u8 *status;
    struct GameGlobals *gameState;
    s32 angle;
    u32 animHandle;
    u8 zero;
    u8 *subState;

    animHandle = entity->animHandle;
    state = entity->state;
    status = (u8 *)state + 0x34;
    stepAnimationTrack((void *)animHandle, status);
    if ((*status & 2) == 0) return;
    sub_08014460(entity);
    subState = state->subState;
    zero = 0;
    subState[2] = 8;
    state->subState[3] = 1;
    gameState = &gMainWorkspace;
    angle = getAngleFromDelta(gameState->playerY - state->posY, gameState->playerX - state->posX);
    setPolarOffset(state, angle, 0x30000);
    ((struct SlotState *)((u8 *)entity + entity->slotIndex * 2))->timer = zero;
    {
        void **callbackTable = &gScriptCallbackTable;
        invokeScriptStep((u8 *)entity + 0x18, (u8 *)entity + 0x22, *callbackTable);
    }
}
