extern void sub_080C31E0(void *, s32);
extern void invokeScriptStep(void *, void *, s32);
extern void startEffectTimer(void *, s32, void *);

/* Actor effect step: bind an animation to the work state, flag the sprite,
 * clear then advance the current script byte, dispatch the script handler,
 * and tail-call the next handler from the actor's function table. */
/**
 * Actor effect step: points the sprite handle at its animation data, starts the effect timer on the
 * work object and sets its motion state, then clears and advances the current script byte and
 * dispatches the script command's handler.
 */
void actorEffectStep(void *actor)
{
    u8 *self = (u8 *)actor;
    void *obj = *(void **)(self + 0x6C);
    void *obj4 = (u8 *)obj + 4;
    u8 *handle = *(u8 **)(self + 0x38);
    u8 zero;

    *(u32 *)(handle + 0x24) = 0x08502C40;
    startEffectTimer((u8 *)obj + 0x20, 0, (void *)0x08502D50);

    {
        u32 flags = *(u16 *)(handle + 2);
        u32 newFlags = 0x10;
        zero = 0;
        newFlags |= flags;
        *(u16 *)(handle + 2) = newFlags;
    }

    *(u32 *)((u8 *)obj + 4) = 0x01400000;
    *(u32 *)((u8 *)obj4 + 4) = 0x01E70000;

    *(u8 *)(self + (s32)*(s16 *)(self + 0x22) * 2 + 0x19) = zero;

    {
        const u32 *cbTable;
        void *frameEntry;
        cbTable = (const u32 *)0x08671BB0;
        frameEntry = self + 0x18;
        invokeScriptStep(frameEntry, self + 0x22, *cbTable);
        *(u8 *)(self + (s32)*(s16 *)(self + 0x22) * 2 + 0x19) += 1;
        frameEntry = (u8 *)frameEntry + (s32)*(s16 *)(self + 0x22) * 2;
        sub_080C31E0(actor, *(u32 *)(*(u32 *)(self + 0x14) + *(u8 *)frameEntry * 4));
    }
}
