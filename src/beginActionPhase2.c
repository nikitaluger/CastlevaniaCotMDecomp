extern void invokeScriptStep(void *, void *, s32);
extern void sub_080C31E0(void *, void *);
extern s32 gScriptCallbackTable[];

// Work state at self+0x3C: +0xEC flip flag, +0xEE/+0xEF phase bytes, +0x114 timer.
struct ActionStepWork {
    u8 pad[0xEC];
    u16 flipFlags;
    u8 pad2[0x26];
    u32 timer;
};

/** Starts the second action-step phase: sets the work state's phase bytes,
 *  copies the sprite's flip flag and a 0x60 duration into the work state,
 *  then advances the script step and dispatches the new step's handler. */
void beginActionPhase2(void *actor) {
    u8 *self = (u8 *)actor;
    u8 *sprite = *(u8 **)(self + 0x38);
    struct ActionStepWork *work = *(struct ActionStepWork **)(self + 0x3C);
    u8 *phase = (u8 *)work + 0xEE;
    *phase++ = 0;
    *phase = 2;
    work->flipFlags = *(u16 *)(sprite + 2) & 0x10;
    work->timer = 0x60;
    {
        u8 zero = 0;
        *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = zero;
    }
    {
        s32 *scriptHandlers = gScriptCallbackTable;
        invokeScriptStep(self + 0x18, self + 0x22, *scriptHandlers);
    }
    *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) += 1;
    {
        u8 *stepBase = self + 0x18;
        s16 idx = *(s16 *)(self + 0x22);
        stepBase += idx * 2;
        sub_080C31E0(self, *(void **)(*(u32 *)(self + 0x14) + *stepBase * 4));
    }
}
