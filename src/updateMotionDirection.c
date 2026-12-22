s32 signOf(s32);
s32 startScriptOnce(s32, s32, s32);
void applyDirectionNudge(void *, void *);
void invokeScriptStep(void *, void *, s32);

/** Per-frame update of a moving effect: runs the linked object's motion and,
 *  once it has been moving for a few frames, sets its horizontal facing from
 *  the sign of its position. After 24 frames it switches the object to state 3
 *  and advances the action script. */
void updateMotionDirection(void *actor) {
    u8 *self = (u8 *)actor;
    u8 *work = *(u8 **)(self + 0x3C);
    u8 *obj = *(u8 **)(self + 0x4C);
    s32 *scriptHandlers;
    applyDirectionNudge(work, obj);
    if (*(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) > 4) {
        if (signOf(*(s32 *)(work + 8)) == -1) {
            *(u8 *)(obj + 0x35) = 0xFF;
        } else {
            *(u8 *)(obj + 0x35) = 1;
        }
    }
    if (*(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) == 0x18) {
        startScriptOnce((s32)obj, 3, 1);
        *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
        scriptHandlers = (s32 *)0x08671BB0;
        invokeScriptStep(self + 0x18, self + 0x22, *scriptHandlers);
    }
}
