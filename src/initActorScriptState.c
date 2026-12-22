extern void startEffectTimer(void *, s32, void *);
extern void sub_0806D588(void *, void *);
extern void invokeScriptStep(void *, void *, s32);
extern void sub_080C31E0(void *, s32);
extern void dispatchActorCallback(void *);

/* Initialize the actor's script/callback state, snap its position to the grid, then advance the script slot and invoke the resulting callback. */
/* Initialize the actor's script/callback state, snap its position to the grid, then advance the script slot and invoke the resulting callback. */ void initActorScriptState(void *entity)
{
    u8 *p = (u8 *)entity;
    void *actor = *(void **)(p + 0x6C);
    void *pos = (u8 *)actor + 4;
    void *script = *(void **)(p + 0x38);

    *(u32 *)((u8 *)pos + 0x18) = *(u32 *)(p + 0x24);
    *(u32 *)(p + 0x24) = (u32)dispatchActorCallback;
    *(u32 *)((u8 *)script + 0x24) = 0x0862ECE4;
    startEffectTimer((u8 *)actor + 0x20, 0, (void *)0x0862ED1C);
    *(u32 *)((u8 *)actor + 4) = 0x780000;
    *(u32 *)((u8 *)pos + 4) = 0x480000;
    sub_0806D588(script, pos);

    *(u8 *)(p + (s32)*(s16 *)(p + 0x22) * 2 + 0x19) = 0;
    {
        const u32 *scriptTable = (const u32 *)0x08671BB0;
        void *entry = p + 0x18;
        invokeScriptStep(entry, p + 0x22, *scriptTable);
        *(u8 *)(p + (s32)*(s16 *)(p + 0x22) * 2 + 0x19) += 1;
        entry = (u8 *)entry + (s32)*(s16 *)(p + 0x22) * 2;
        sub_080C31E0(entity, *(u32 *)(*(u32 *)(p + 0x14) + *(u8 *)entry * 4));
    }
}
