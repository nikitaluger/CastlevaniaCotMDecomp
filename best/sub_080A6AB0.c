typedef s32 (*TrigFn)(s32);
typedef void (*ScriptFn)(void *, void *, s32);

extern TrigFn gTrigFuncTable;
extern ScriptFn gMenuScriptCallback;
extern void refreshMotionTrail(u8 *, u8 *);

void sub_080A6AB0(void *actor)
{
    u8 *self = (u8 *)actor;
    u8 *work = *(u8 **)(self + 0x3C);
    u8 *state = work + 0x48;
    s32 *ctr = (s32 *)(work + 0x110);
    s32 *other = (s32 *)(state + 0xC8);
    s32 v;
    s32 angle;
    s32 trig;
    s32 mag;
    TrigFn fn;

    v = *ctr;
    if (v > 0) {
        v -= 0x20;
        *ctr = v;
        if (v < 0) {
                     s32 v_a1; v_a1 = 0; *ctr = v_a1; }
        v = *other;
    } else {
        v += 0x20;
        *ctr = v;
        if (v <= 0) goto alt;
        *ctr = 0;
        v = *other;
    }
    if (v > 0) {
        angle = *(s32 *)(state + 0xC0) - 0x4000;
    } else {
alt:
        angle = *(s32 *)(state + 0xC0) + 0x4000;
    }
    angle &= 0xFFFF;

    fn = gTrigFuncTable;
    trig = fn(angle + 0x4000);
    mag = *other;
    if (mag < 0) mag = -mag;
    *(s32 *)(state + 0xB4) = (trig * mag) >> 10;

    trig = fn(angle);
    mag = *other;
    if (mag < 0) mag = -mag;
    *(s32 *)(state + 0xB8) = (trig * mag) >> 10;

    refreshMotionTrail(self, state);
    if (*other == 0) {
        s32 slot = *(s16 *)(self + 0x22);
        *(u8 *)(self + slot * 2 + 0x17) = 0;
        ((void (*)(void *, void *, s32))gMenuScriptCallback)(self + 0x18, self + 0x22, 0);
    }
}
