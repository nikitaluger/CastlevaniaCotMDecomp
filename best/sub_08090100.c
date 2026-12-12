s32 isGameStatusFlagSet(s32);
void setObjectAnimationFrame(void *, void *, s32, s32);
void playSound(s32);
void _call_via_r3(void *, void *, s32, void *);
void startScriptStep(void *, void *, void *);

typedef struct Rec_sub_08090100_target {
    u8 pad0[0x6];
    u16 m6;
    u16 m8;
    u16 mA;
    u16 mC;
} Rec_sub_08090100_target;
void sub_08090100(u8 *entity)
{
    u8 *sprite;
    u8 *state;
    u8 *animTrack;
    u8 *temp;

    do { temp = *(u8 **)(entity + 0x38); } while (0);
    sprite = temp;
    state = *(u8 **)(entity + 0x3C);
    animTrack = state + 0x20;

    if (isGameStatusFlagSet(*(u16 *)(*(u8 **)(state + 0x1C) + 2)) != 0) {
        s16 frame;
        Rec_sub_08090100_target *target;

        frame = *(s16 *)((u8 *)0x081003E4 + *(s32 *)state * 4 + 2);
        setObjectAnimationFrame(sprite, animTrack, frame, 0);

        target = *(u8 **)(state + 4);
        target->m6 = 10;
        target->m8 = 6;
        target->mA = 4;
        target->mC = 0xFFFA;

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
            do { do { startScriptStep(entity + 0x18, entity + 0x22, *(void **)0x08671BB0); } while (0); } while (0);
        }
    }
}
