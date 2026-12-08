extern void updateFacingFlipTimer(void *owner, void *work, void *p, s32 a, s32 b);
extern s32 scaleByRandom(s32 a);
extern void setObjectAnimationFrame(void *owner, void *anim, s32 dir, s32 flag);
extern void setAnimationFrame(void *owner, void *anim, s32 dir, s32 flag);
extern s32 getSpriteFacingSign(void *owner);
extern s32 sub_08014114(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern void _call_via_r3(void *a, void *b, s32 c, void *fn);

void sub_080476A0(u8 *obj)
{
    u8 *owner = *(u8 **)(obj + 0x38);
    u8 *work = *(u8 **)(obj + 0x3C);
    u8 *anim = work + 0x34;
    u8 *mover = work + 0x48;

    updateFacingFlipTimer(owner, work, work + 0x50, 0x3C, 0x78);

    *(u16 *)(mover + 0xA) = *(u16 *)(mover + 0xA) - 1;

    if ((s16)*(u16 *)(mover + 0xA) < 0) {
        if (*(u8 *)(anim + 0) & 2) {
            *(u16 *)(mover + 0xA) = scaleByRandom(0x79) + 0x3C;
            *(s32 *)(work + 0x10) = (*(s32 *)(work + 8) < *(s32 *)(work + 0x48)) ? 0x4000 : -0x4000;
            if (getSpriteFacingSign(owner) * *(s32 *)(work + 0x10) > 0)
                setObjectAnimationFrame(owner, anim, 0, 1);
            else
                setObjectAnimationFrame(owner, anim, 4, 1);
        } else {
            if (getSpriteFacingSign(owner) * *(s32 *)(work + 0x10) > 0)
                setAnimationFrame(owner, anim, 0, 0);
            else
                setAnimationFrame(owner, anim, 4, 0);
        }
    } else {
        if (getSpriteFacingSign(owner) * *(s32 *)(work + 0x10) > 0)
            setAnimationFrame(owner, anim, 0, 1);
        else
            setAnimationFrame(owner, anim, 4, 1);
    }

    *(u16 *)(mover + 0xC) = *(u16 *)(mover + 0xC) - 1;

    if ((s16)*(u16 *)(mover + 0xC) < 0) {
        if (sub_08014114(*(s32 *)(work + 8), *(s32 *)(work + 0xC), 0, 0, 0, 0) == 1) {
            *(u16 *)(mover + 0xC) = scaleByRandom(0x79) + 0x78;
            *(u8 *)(obj + 0x19 + *(s16 *)(obj + 0x22) * 2) = 0;
            _call_via_r3(obj + 0x18, obj + 0x22, 1, *(void **)0x08671BD0);
        } else {
            *(u16 *)(mover + 0xC) = *(u16 *)(mover + 0xC) + 0x14;
        }
    }
}
