extern void setObjectAnimation(s32, void *, u16, u8);
extern void advanceAnimTrack(s32, void *);
extern void sub_0809E3B4(void *, void *);
extern void setTrackAnimFrame(s32, void *, u16, s32, s32);
extern void sub_080C31E4(void *, void *, s32);

void sub_0809D78C(u8 *entity)
{
    s32 sprite = *(s32 *)(entity + 0x38);
    u8 *work = *(u8 **)(entity + 0x3C);
    u8 *anim = work + 0x34;
    u8 *parts = work + 0x48;
    s32 v = *(u8 *)(work + 0x84) + 1;

    *(u8 *)(work + 0x84) = v;
    switch (v & 0x1f) {
    case 7:
    case 0x1f:
        *(s32 *)(work + 0xc) -= 0x20000;
        break;
    case 0xf:
    case 0x17:
        *(s32 *)(work + 0xc) += 0x20000;
        break;
    }

    setObjectAnimation(sprite, anim, 0x14, 0);
    advanceAnimTrack(sprite, anim);
    sub_0809E3B4(*(void **)(parts + 0x20), parts + 0x14);
    if (*(u8 *)(parts + 0x14) == 4) {
        setTrackAnimFrame(sprite, anim, 0x14, 0xFFFF0000, 0);
        *(u8 *)(entity + (*(s16 *)(entity + 0x22) * 2) + 0x19) = 0;
        {
            s32 *lit = (s32 *)0x08671BB0;
            sub_080C31E4(entity + 0x18, entity + 0x22, *lit);
        }
    }
}
