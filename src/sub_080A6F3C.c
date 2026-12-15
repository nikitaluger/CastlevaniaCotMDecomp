extern s32 sub_080C31E0(s32, s32);
extern void startScriptStep(void *, void *, s32);
extern void refreshMotionTrail(u8 *, u8 *);
extern void playSound(u16);
extern void spawnSpreadProjectile(void *, void *);

void sub_080A6F3C(void *arg0)
{
    u8 *self = (u8 *)arg0;
    u8 *state = (u8 *)(*(u32 *)(self + 0x3c));
    s32 scale_2;
    u8 *work = state + 0x48;
    s32 angle = *(s32 *)(state + 0x13c);
    s32 scale;
s32 __repair_phase_scale;
    s32 x;
    s32 x2;
    s32 v;
    s32 **fnSlot;

    if (angle <= 0x7fff) {
        s32 **slot = (s32 **)0x08671BFC;
        scale = ((sub_080C31E0(angle + 0x4000, *slot) * 30) * 3) >> 16;
    } else {
        s32 **slot = (s32 **)0x08671BFC;
        scale = ((sub_080C31E0(angle + 0x4000, *slot) - 0x10000) * 0x2d) >> 16;
    }

    x = *(s32 *)(work + 0xc0);
    x2 = x + 0x5000;
    {
        s32 **slot = (s32 **)0x08671BFC;
        do { *(s32 *)(work + 0xb4) = (sub_080C31E0(x + 0x9000, *slot) * scale) >> 8; } while (0);
    }
    {
        s32 **slot = (s32 **)0x08671BFC;
        *(s32 *)(work + 0xb8) = (sub_080C31E0(x2, *slot) * scale) >> 8;
    }

    refreshMotionTrail(self, work);

    scale_2 = *(s32 *)(work + 0xf8); __repair_phase_scale = scale_2 - 1;
    *(s32 *)(work + 0xf8) = __repair_phase_scale;
    if (*(s32 *)(work + 0xf4) <= 0xefff && __repair_phase_scale == 0) {
        *(s32 *)(work + 0xf8) = 0xc;
        playSound(0x176);
        spawnSpreadProjectile(self, work);
    }

    v = *(s32 *)(work + 0xf4) + 0x100;
    *(s32 *)(work + 0xf4) = v;
    if (v > 0xf000)
        *(u8 *)(work + 0xa6) = 0;
    else if (v > 0xe000)
        *(u8 *)(work + 0xa6) = 1;

    if (*(s32 *)(work + 0xf4) > 0xffff) {
        *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
        fnSlot = (s32 **)0x08671BB0;
        startScriptStep(self + 0x18, self + 0x22, *fnSlot);
    }
}
