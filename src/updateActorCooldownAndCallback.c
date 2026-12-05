extern void *gMenuScriptCallback;
extern void sub_0806AB04(void *, void *, void *, void *);
extern s32 stepDelayTimer(void *, void *);
extern u16 selectTileActionStep(void *, void *, void *, void *);
extern void sub_0806A884(void *, void *);
extern s32 syncViewPosition(void *, void *);
extern void resetActionResultState(void *, void *, void *, void *);
extern void sub_0806C6B0(void *, void *, void *, void *);
extern void *spawnEntity(void *, s32, s32, s32);
extern void sub_0806D7B4(void *, s32);
extern void spawnRoom34Object(void *, void *);
extern void sub_080C31E8(void *, void *, u16, s32);

/* Per-frame actor update: refresh camera/mode state and tick the actor's timer;
 * when the timer expires, spawn the cooldown effect and fire the type's
 * callback, then run the main object update. */
/* Per-frame actor update: refresh camera/mode state and tick the actor's timer; when the timer expires, spawn the cooldown effect and fire the type's callback, then run the main object update. */ void updateActorCooldownAndCallback(u8 *actor) {
    u8 *state = *(u8 **)(actor + 0x6C);
    u8 *objTail = state + 4;
    u8 *position = *(u8 **)(actor + 0x38);
    u8 *obj = objTail;
    s32 timerStatus;
    u8 *cooldown;
    s32 cooldownValue;
    void **callback;
    u8 *cbArgA;
    u8 *cbArgB;
    u16 callbackValue;
    if (syncViewPosition(obj, obj) == 0) {
        resetActionResultState(actor, position, obj, obj);
        sub_0806AB04(actor, position, obj, obj);
        sub_0806A884(position, obj);
        timerStatus = stepDelayTimer(state + 0x2C, position);
        if (timerStatus == 0) {
            void *spawned;
            spawnRoom34Object(actor, obj);
            cooldown = state + 0xC4;
            cooldownValue = *(s32 *)cooldown;
            if (cooldownValue != 0) {
                sub_0806D7B4(obj, cooldownValue << 16);
                spawned = spawnEntity(actor, 0x3C, 0xA, 0x12);
                if (spawned != 0) *(u16 *)((u8 *)spawned + 0x7C) = 1;
                *(s32 *)cooldown = timerStatus;
            }
            (actor + *(s16 *)(actor + 0x22) * 2)[0x17] = 0;
            callback = &gMenuScriptCallback;
            cbArgA = actor + 0x18;
            cbArgB = actor + 0x22;
            callbackValue = selectTileActionStep(actor, position, objTail, obj);
            sub_080C31E8(cbArgA, cbArgB, callbackValue, *callback);
        }
        sub_0806C6B0(actor, position, objTail, obj);
    }
}
