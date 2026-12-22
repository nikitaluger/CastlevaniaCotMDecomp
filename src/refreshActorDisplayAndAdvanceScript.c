extern s32 scaleByRandom(s32);
extern void playTimedSoundEffect(s32, void *, s32, void *);
extern void sub_080A1744(void *, void *);
extern void sub_080A1780(void *, void *, void *);
extern void sub_080C31E0(void *, void *);
extern void invokeScriptStep(void *, void *, s32);

/* Refresh an actor's display flags and animation parameters (including a
 * randomized value), then advance its action script: clear and bump the script
 * counter and dispatch the handler selected by the script. */
/* Refresh an actor's display flags and animation parameters (including a randomized value), then advance its action script: clear and bump the script counter and dispatch the handler selected by the script. */ void refreshActorDisplayAndAdvanceScript(u8 *entity) {
    u8 *actor = *(u8 **)(entity + 0x38);
    u8 *enemy = *(u8 **)(entity + 0x3C);
    u8 *timerPtr = 0x34 + enemy;
    u8 *work = enemy + 0x48;
    u8 *script;
    s32 zero;
    s32 *eventPtr;
    u32 clearOff, stepOff, dispatchOff;

    playTimedSoundEffect(0xB8 << 1, enemy + 0x60, 0xA, enemy + 0x64);
    sub_080A1744(actor, enemy);
    zero = 0;
    *(u8 *)(work + 0x16) = 1;
    *(s32 *)(entity + 4) = scaleByRandom(0xB4) + 0xB4;
    sub_080A1780(actor, timerPtr, work);
    clearOff = *(s16 *)(entity + 0x22);
    clearOff <<= 1;
    clearOff += (u32)entity;
    *(u8 *)(clearOff + 0x19) = zero;
    eventPtr = (s32 *)0x08671BB0;
    script = entity + 0x18;
    invokeScriptStep(script, entity + 0x22, *eventPtr);
    stepOff = *(s16 *)(entity + 0x22);
    stepOff <<= 1;
    stepOff += (u32)entity;
    *(u8 *)(stepOff + 0x19) += 1;
    dispatchOff = *(s16 *)(entity + 0x22);
    dispatchOff <<= 1;
    script += dispatchOff;
    sub_080C31E0(entity, *(void **)(*(u8 *)script * 4 + *(s32 *)(entity + 0x14)));
}
