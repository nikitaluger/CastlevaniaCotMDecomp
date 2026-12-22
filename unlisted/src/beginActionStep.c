extern void invokeScriptStep(void *, void *, s32);
extern void sub_080C31E0(void *, void *);
extern s32 gScriptCallbackTable[];

// Work state at self+0x3C: +0xEC flip flag, +0xEE/+0xEF phase bytes, +0x114 motion.
struct ActionStepWork {
    u8 pad[0xEC];
    u16 flipFlags;
    u8 pad2[0x26];
    u32 motion;
};

/** Starts a new action step for an actor: resets the step byte, sets the work
 *  state's phase bytes, copies the sprite's flip flag and sets the motion
 *  value, then runs the current script step, advances it and dispatches the
 *  handler registered for the new step. */
void beginActionStep(void *actor) {
    u8 *self = (u8 *)actor;
    u8 *sprite = *(u8 **)(self + 0x38);
    struct ActionStepWork *work = *(struct ActionStepWork **)(self + 0x3C);
    u8 *phase = (u8 *)work + 0xEE;
    *phase++ = 0;
    *phase = 1;
    work->flipFlags = *(u16 *)(sprite + 2) & 0x10;
    work->motion = 0x180;
    {
        u8 zero = 0;
        *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = zero;
    }
    {
        s32 *scriptTable = gScriptCallbackTable;
        invokeScriptStep(self + 0x18, self + 0x22, *scriptTable);
    }
    *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) += 1;
    {
        u8 *actionEntry = self + 0x18;
        s16 stepIndex = *(s16 *)(self + 0x22);
        actionEntry += stepIndex * 2;
        sub_080C31E0(self, *(void **)(*(u32 *)(self + 0x14) + *actionEntry * 4));
    }
}
