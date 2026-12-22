/*
 * Actor script step: rotate a child offset about the actor using its work
 * angle to obtain a target point, then steer the work body toward it. Once
 * within tolerance, clear this step's flag and run the next-step callback
 * held in gScriptCallbackTable.
 */
extern void invokeScriptStep(void *, void *, s32);
extern s32 isPointWithinRange(void *, s32, s32, s32, s32);
extern void sub_08014B1C(void *, void *, s32, s32);
extern void computeRotatedChildOffset(void *, s32, s32 *, s32 *);
extern s32 gScriptCallbackTable[];

void sub_0802754C(void *self) {
    s32 targetX;
    s32 targetY;
    void *work;
    s32 *stepCallback;

    work = *(void **)((u8 *)self + 0x3C);
    computeRotatedChildOffset(self, *(s32 *)((u8 *)work + 0x50), &targetX, &targetY);
    if (isPointWithinRange(work, targetX, targetY, 0xC0000, 0xC0000) == 1) {
        *(u8 *)((u8 *)self + *(s16 *)((u8 *)self + 0x22) * 2 + 0x19) = 0;
        stepCallback = gScriptCallbackTable;
        invokeScriptStep((u8 *)self + 0x18, (u8 *)self + 0x22, *stepCallback);
        return;
    }
    sub_08014B1C(work, (u8 *)work + 0x74, targetX, targetY);
}
