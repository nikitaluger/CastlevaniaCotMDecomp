void sub_0803B0D0(void *moveState);
void sub_0803B0D8(void *work, void *moveState, s32 speed);
void setObjectAnimationFrame(void *sprite, void *animState, s32 frame, s32 flag);
void setSpriteFlipForDirection(void *sprite, void *direction);
void sub_080C31E0(void *actor, void *handler);
void invokeScriptStep(void *actionList, void *scriptIndex, s32 scriptId);
void processEnemyScriptStep(void *arg0) {
    u8 *actor = (u8 *)arg0;
    void *sprite = *(void **)(actor + 0x38);
    void *actorData = *(void **)(actor + 0x3C);
    void *animTrack = (u8 *)actorData + 0x34;
    void *moveState = (u8 *)actorData + 0x48;
    u32 *scriptCmdTable;
    u8 *actionList;
    u8 *scriptIndexPtr;

    /* Runs an enemy AI step: updates movement/facing and animation,
     * executes the current script command, advances the script index,
     * then switches the actor to the handler from the action list. */
    sub_0803B0D0(moveState);
    sub_0803B0D8(actorData, moveState, 0x4000);
    *(void **)((u8 *)actorData + 0x10) = *(void **)((u8 *)actorData + 0x48);
    setObjectAnimationFrame(sprite, animTrack, 0, 1);
    setSpriteFlipForDirection(sprite, *(void **)((u8 *)actorData + 0x10));
    *(u8 *)(actor + *(s16 *)(actor + 0x22) * 2 + 0x19) = 0;
    scriptCmdTable = (u32 *)0x08671BB0;
    actionList = actor + 0x18;
    scriptIndexPtr = actor + 0x22;
    invokeScriptStep(actionList, scriptIndexPtr, *scriptCmdTable);
    *(u8 *)(actor + *(s16 *)(actor + 0x22) * 2 + 0x19) += 1;
    actionList += *(s16 *)(actor + 0x22) * 2;
    sub_080C31E0(actor, *(void **)(*(u8 *)actionList * 4 + *(u32 *)(actor + 0x14)));
}
