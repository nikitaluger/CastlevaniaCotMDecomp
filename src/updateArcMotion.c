typedef s32 (*TrigFn)(s32);
typedef void (*ScriptCb)(void *, void *, s32);
extern void refreshMotionTrail(u8 *, u8 *);
extern u32 gTrigFuncTable[];
extern u32 gMenuScriptCallback[];

/* Update an arc/swing motion: adjust the entity's angle and speed, recompute its X/Y velocity from the trig table, refresh the motion trail, and fire the completion callback once motion stops. */ void updateArcMotion(void *arg0) {
    u8 *self = (u8 *)arg0;
    u8 *work = *(u8 **)(self + 0x3C);
    u8 *entity = 0x48 + work;
    TrigFn *trig;
    s32 angle;
    s32 acc;
    s32 *accPtr;
    s32 slot;
    s32 delta;

    if (*(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) == 8)
        *(u8 *)(work + 0xEE) = 1;
    else if (*(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) == 0x10)
        *(u8 *)(work + 0xEE) = 0;

    angle = *(s32 *)(entity + 0xC0) - 0x4800;
    acc = *(s32 *)(entity + 0xFC);
    accPtr = (s32 *)(entity + 0xFC);
    if (acc > 0)
        *accPtr = acc - 0x10000;
    else if (acc < 0)
        *accPtr = acc + 0x10000;

    slot = ((s16 *)accPtr)[1];
    trig = (TrigFn *)&gTrigFuncTable[0];

    *(s32 *)(entity + 0xB4) = (slot * (*trig)(angle + 0x4000)) >> 8;
    *(s32 *)(entity + 0xB8) = (slot * (*trig)(angle)) >> 8;

    refreshMotionTrail(self, entity);

    if (*accPtr == 0) {
        ScriptCb *cb;
        *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x17) = 0;
        cb = (ScriptCb *)&gMenuScriptCallback[0];
        (*cb)(self + 0x18, self + 0x22, 0);
    }
}
