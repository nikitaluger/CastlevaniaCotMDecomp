extern void updateFacingFlipTimer(void *, void *, u16 *, u16, s32);
extern void setAnimationFrame(s32, void *, u16, u8);
extern s32 absXFromFocus(s32);
extern s32 absYFromFocus(s32);
extern s32 signOf(s32);
extern s32 getSpriteFacingSign(void *);
extern void sub_080C31E8(void *, void *, u32, u32);
extern u32 scaleByRandom(u32);

/* Boss-facing script step: run the facing-flip timer, set the animation frame,
 * and turn the boss toward the focus when close; otherwise advance the facing
 * phase and select the matching script step. */
void updateBossFacingStep(void *thread) {
    u8 *self = (u8 *)thread;
    void *sprite;
    u8 *boss;
    u8 *animTrack;
    u8 *facing;
    s32 __repair_phase_facing;

    sprite = *(void **)(self + 0x38);
    boss = *(u8 **)(self + 0x3C);
    animTrack = boss + 0x34;
    facing = boss + 0x48;

    do { updateFacingFlipTimer(sprite, boss, (u16 *)facing, 0x5A, 0x78); } while (0);
    setAnimationFrame((s32)sprite, animTrack, 0, 1);

    if (*(s16 *)(facing + 2) == 0) {
        if (absXFromFocus(*(s32 *)(boss + 8)) <= 0x300000) {
            if (absYFromFocus(*(s32 *)(boss + 0xC)) <= 0x300000) {
                if (signOf(*(s32 *)(boss + 8)) == getSpriteFacingSign(sprite)) {
                    if (*(u16 *)(boss + 2) & 4) {
                        if (getSpriteFacingSign(sprite) > 0)
                            *(u32 *)(boss + 0x10) = 0x8000;
                        else
                            *(u32 *)(boss + 0x10) = 0xFFFF8000;

                        *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
                        {
                            u32 *scriptPtr = (u32 *)0x08671BD0;
                            sub_080C31E8(self + 0x18, self + 0x22, 1, *scriptPtr);
                        }
                        return;
                    }
                }
            }
        }
        goto L724;
    }

L724:
    {
        s32 delay = *(u16 *)(facing + 4);
        delay--;
        *(u16 *)(facing + 4) = delay;
        if ((s16)delay < 0) {
            if (*(u16 *)(boss + 2) & 4) {
                if (signOf(*(s32 *)(boss + 8)) == getSpriteFacingSign(sprite)) {
                    if (getSpriteFacingSign(sprite) > 0)
                        *(u32 *)(boss + 0x10) = 0x8000;
                    else
                        *(u32 *)(boss + 0x10) = 0xFFFF8000;

                    *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
                    {
                        u32 *scriptPtr = (u32 *)0x08671BD0;
                        sub_080C31E8(self + 0x18, self + 0x22, 1, *scriptPtr);
                    }
                    return;
                }
            }
            *(u16 *)(facing + 4) = (u16)(scaleByRandom(0x97) + 0x1E);
        }
    }

    if (*(s16 *)(facing + 2) == 0) {
        if ((*(u16 *)(boss + 2) & 1) && (*(u16 *)(boss + 2) & 4)) {
            if (signOf(*(s32 *)(boss + 8)) == getSpriteFacingSign(sprite)) {
                *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
                goto script2;
            }
        }
    }

    __repair_phase_facing = absXFromFocus(*(s32 *)(boss + 8));
    if (*(s16 *)(facing + 2) == 0) {
        if (__repair_phase_facing <= 0x002FFFFF)
            *(s16 *)(facing + 2) = 1;
    } else {
        if (__repair_phase_facing > 0x400000) {
            *(s16 *)(facing + 2) = 0;
        } else if (*(u16 *)(boss + 2) & 1) {
            *(s16 *)(facing + 2) = 0;
        }
    }

    __repair_phase_facing = signOf(*(s32 *)(boss + 8));
    if (*(s16 *)(facing + 2) == 0) {
        *(u32 *)(boss + 0x10) = ((u32)__repair_phase_facing) << 16;
        return;
    }

    if (*(u16 *)(boss + 2) & 4) {
        *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
script2:
        {
            u32 *scriptPtr = (u32 *)0x08671BD0;
            sub_080C31E8(self + 0x18, self + 0x22, 2, *scriptPtr);
        }
        return;
    }

    *(s16 *)(facing + 2) = 0;
}
