extern void forceAnimationFrame(s32, u8 *, u16, u8);
extern void setEffectBehavior(void *, u8);
extern s32 divideInt(s32, s32);
extern void setSpriteFlipForDirection(s32, s32);
extern void playSound(u16);
extern void invokeScriptStep(void *, void *, s32);
extern void sub_080C31E8(void *, void *, s32, s32);
extern void sub_080C31E0(void *, s32);

void sub_080999D8(u8 *entity)
{
    s32 sprite;
    u8 *work;
    u8 *anim;
    u8 *state;
    s32 v;
    s32 r;
    s32 r_1;
    s32 r_2;
    s32 threshold;
    s32 slot;
s32 __repair_phase_slot;
  s32 slot_web;
    
  u8 command_web;
    u32 zero;
    u8 temp;
    s32 *pBD0;
    s32 *pBB0;

    sprite = *(s32 *)(entity + 0x38);
    work = *(u8 **)(entity + 0x3C);
    anim = work + 0x34;
    state = work + 0x48;

    forceAnimationFrame(sprite, anim, 0xF, 0);
    setEffectBehavior(*(void **)(state + 8), 1);
    zero = 0;
    *(u8 *)(state + 0x1E) = 1;
    *(u8 *)(work + 0x69) = 0;
    *(u16 *)(work + 4) |= 4;

    v = *(s32 *)(work + 8);
    {
        s32 limit = 0x80 << 17;
        threshold = 0xC4 << 17;
        if (v > limit) {
            threshold = 0xF0 << 15;
        }
    }
    *(u32 *)(work + 0x14) = 0xFFFD8000;
    r_1 = threshold - v;
    if (r_1 < 0) {
        r_1 = v - threshold;
    }
    r_2 = divideInt(r_1, 0x1C);
    *(s32 *)(work + 0x10) = r_2;
    if (*(s32 *)(work + 8) > threshold) {
        *(s32 *)(work + 0x10) = -r_2;
    }
    setSpriteFlipForDirection(sprite, *(s32 *)(work + 0x10));

    if (*(s32 *)(work + 8) == threshold) goto do_low;
    r = *(s32 *)(work + 0x10);
    if (r < 0) {
        r = -r;
    }
    if (r > 0x17FF) goto do_high;

do_low:
    {
        u8 *stepStream;
        slot = *(s16 *)(entity + 0x22);
        *(u8 *)(entity + 0x19 + slot * 2) = 0;
        pBD0 = (s32 *)0x08671BD0;
        stepStream = entity + 0x18;
        sub_080C31E8(pBD0 ? entity + 0x18 : entity + 0x18, entity + 0x22, 3, *pBD0);
        __repair_phase_slot = *(s16 *)(entity + 0x22);
        *(u8 *)(entity + 0x19 + __repair_phase_slot * 2) += 1;
        stepStream += *(s16 *)(entity + 0x22) * 2;
        temp = *stepStream;
        sub_080C31E0(entity, *(s32 *)(*(u8 **)(entity + 0x14) + temp * 4));
        return;
    }

do_high:
    {
        u8 *stepStream;
        playSound(0x165);
        slot = *(s16 *)(entity + 0x22);
        *(u8 *)(entity + 0x19 + slot * 2) = (u8)zero;
        pBB0 = (s32 *)0x08671BB0;
        stepStream = entity + 0x18;
        invokeScriptStep(stepStream, entity + 0x22, *pBB0);
        slot_web = *(s16 *)(entity + 0x22);
        *(u8 *)(entity + 0x19 + slot_web * 2) += 1;
        stepStream += *(s16 *)(entity + 0x22) * 2;
        command_web = *stepStream;
        sub_080C31E0(entity, *(s32 *)(*(u8 **)(entity + 0x14) + command_web * 4));
    }
}
