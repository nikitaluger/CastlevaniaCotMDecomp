extern void advanceMotion(void *, s32);
extern void setPolarOffset(void *, s32, s32);
extern void applyDirectionNudge(void *, void *);
extern void invokeScriptStep(void *, void *, s32);

/* Move a scripted actor in a curving arc: ramp its speed toward a target,
 * turn it a little each frame, integrate the motion, then dispatch a
 * follow-up script when the current step byte reaches 0x70. */
/* Move a scripted actor in a curving arc: ramp speed toward a target, turn slightly each frame, integrate motion, then dispatch a follow-up script when the step byte reaches 0x70. */ void moveScriptedActorArc(u8 *self) {
    u8 *body;
    u8 *motion;
    u8 *param;
    s32 speed;

    body = *(u8 **)(self + 0x3C);
    motion = body + 0x48;
    param = *(u8 **)(self + 0x4C);

    if (*(s32 *)(body + 0x14) < 0) {
        applyDirectionNudge(body, param);
    }

    if (*(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) <= 0x5F) {
        speed = *(s32 *)(motion + 0x10) + 0x2000;
        *(s32 *)(motion + 0x10) = speed;
        if (speed > 0x20000) {
            *(s32 *)(motion + 0x10) = 0x20000;
        }
    } else {
        speed = *(s32 *)(motion + 0x10) - 0x2000;
        *(s32 *)(motion + 0x10) = speed;
        if (speed < 0) {
            *(s32 *)(motion + 0x10) = 0;
        }
    }

    *(s32 *)(motion + 0x14) = *(s32 *)(motion + 0x14) - ((s8)*(u8 *)(param + 0x35) << 8);
    setPolarOffset(body, *(s32 *)(motion + 0x14), *(s32 *)(motion + 0x10));
    advanceMotion(body, 0);

    if (*(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) == 0x70) {
        *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
        {
            s32 *nv = (s32 *)0x08671BB0;
            invokeScriptStep(self + 0x18, self + 0x22, *nv);
        }
    }
}
