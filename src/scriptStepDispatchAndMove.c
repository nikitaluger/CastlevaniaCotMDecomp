struct ScriptActor {
    u8 _0x00[0x14];
    u32 jumpTable;
    u8 _0x18[0x0A];
    s16 stepIndex;
    u32 field_0x24;
    u8 _0x28[0x10];
    u32 source;
    u32 actor;
};
struct MovingActor {
    u8 _0x00[0x08];
    s32 position;
    u8 _0x0C[0x04];
    u32 direction;
    u8 _0x14[0x34];
    s32 target;
};
extern void setAnimationFrame(void *, void *, s32, s32);
extern void sub_080C31E0(void *, void *);
extern void sub_080C31E8(void *, void *, s32, s32);
extern void *gScriptStepCallbacks;

/* Dispatch the current script command, then pick a movement direction from
 * the actor's position relative to its target and end the step. */
void scriptStepDispatchAndMove(struct ScriptActor *scriptActor)
{
    void *scriptSource;
    struct MovingActor *movingActor;
    u8 *statusFlags;
    u8 *stepData;
    s32 step;
    s32 direction;

    scriptSource = (void *)scriptActor->source;
    movingActor = (struct MovingActor *)scriptActor->actor;
    statusFlags = (u8 *)movingActor + 0x34;
    setAnimationFrame(scriptSource, statusFlags, 0x5, 0);
    movingActor->direction = 0;
    scriptActor->jumpTable = 0x0866DB74;
    scriptActor->stepIndex += 1;
    ((u8 *)scriptActor)[scriptActor->stepIndex * 2 + 0x19]++;
    step = scriptActor->stepIndex * 2;
    stepData = (u8 *)scriptActor + 0x18;
    sub_080C31E0(scriptActor, *(void **)(scriptActor->jumpTable + *(u8 *)(stepData + step) * 4));
    scriptActor->stepIndex -= 1;
    if (*statusFlags & 2) {
        if (movingActor->position > movingActor->target)
            direction = 0xFFFF3000;
        else
            direction = 0xD000;
        movingActor->direction = direction;
        ((u8 *)scriptActor)[scriptActor->stepIndex * 2 + 0x19] = 0;
        {
            void **lit = &gScriptStepCallbacks;
            sub_080C31E8(stepData, (u8 *)scriptActor + 0x22, 0, *lit);
        }
    }
}
