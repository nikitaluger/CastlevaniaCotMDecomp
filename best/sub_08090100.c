s32 isGameStatusFlagSet(s32);
void setObjectAnimationFrame(void *, void *, s32, s32);
void playSound(s32);
void _call_via_r3(void *, void *, s32, void *);
void startScriptStep(void *, void *, void *);

void sub_08090100(u8 *entity)
{
    u8 *sprite;
    u8 *state;
    u8 *animTrack;

    sprite = *(u8 **)(entity + 0x38);
    state = *(u8 **)(entity + 0x3C);
    animTrack = state + 0x20;

    if (isGameStatusFlagSet(*(u16 *)(*(u8 **)(state + 0x1C) + 2)) != 0) {
        s16 frame;
        u8 *target;

        frame = *(s16 *)((u8 *)0x081003E4 + *(s32 *)state * 4 + 2);
        setObjectAnimationFrame(sprite, animTrack, frame, 0);

        target = *(u8 **)(state + 4);
        *(u16 *)(target + 6) = 10;
        *(u16 *)(target + 8) = 6;
        *(u16 *)(target + 10) = 4;
        *(u16 *)(target + 12) = 0xFFFA;

        *(u8 *)((u32)entity + (u32)(*(s16 *)(entity + 0x22)) * 2 + 0x19) = 0;
        _call_via_r3(entity + 0x18, entity + 0x22, 4, *(void **)0x08671BD0);
    } else {
        s16 v;

        v = *(s16 *)(state + 0x16);
        if (v == 1) {
            s16 frame;

            frame = *(s16 *)((u8 *)0x081003E4 + *(s32 *)state * 4);
            setObjectAnimationFrame(sprite, animTrack, frame, 0);

            *(s16 *)(state + 0x14) = 1;
            playSound(0x1B2);

            *(u8 *)((u32)entity + (u32)(*(s16 *)(entity + 0x22)) * 2 + 0x19) = 0;
            startScriptStep(entity + 0x18, entity + 0x22, *(void **)0x08671BB0);
        }
    }
}
