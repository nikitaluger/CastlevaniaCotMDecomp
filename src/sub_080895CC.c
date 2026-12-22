struct S_D { u8 _0[0x10]; u32 f10; u32 f14; u8 _1[0x1824]; };
extern struct S_D gMainWorkspace;
extern void invokeScriptStep(void *, void *, s32);
extern void startEffectTimer(void *, s32, s32);
extern void stepDelayTimer(void *, void *);
extern void sub_0806D588(void *, void *);
extern void resolveHorizontalMove(void *);

/* Move a physics body with collision, start a scripted reaction while the game
 * is outside mode 0x11, then advance the body's timer and screen position. */
void sub_080895CC(void *actor) {
    u8 *self = (u8 *)actor;
    u8 *body = *(u8 **)(self + 0x6C);
    u8 *bodyDyn = body + 4;
    u8 *owner = *(u8 **)(self + 0x38);
    s32 *scriptData;
    resolveHorizontalMove(bodyDyn);
    if (gMainWorkspace.f14 != 0x11) {
        startEffectTimer(body + 0x20, 0, 0x08506444);
        *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
        scriptData = (s32 *)0x08671BB0;
        invokeScriptStep(self + 0x18, self + 0x22, *scriptData);
    }
    stepDelayTimer(body + 0x20, owner);
    sub_0806D588(owner, bodyDyn);
}
