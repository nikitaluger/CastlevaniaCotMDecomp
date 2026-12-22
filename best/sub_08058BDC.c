extern s32 isOutsideCameraBounds(s32 a, s32 b);
extern void _call_via_r1(void *a, void *fn);
extern void stepAnimationTrack(void *owner, void *anim);
extern void advanceMotion(void *work, s32 a);

void sub_08058BDC(u8 *obj_in)
{
  u8 * obj;
    u8 *owner = *(u8 **)(obj_in + 0x38);
    u8 *work = *(u8 **)(obj_in + 0x3C);
    u8 *anim = work + 0x34;
  obj = obj_in;

    *(u8 *)(*(s32 *)(work + 0x28) + 1) = 1;

    if (isOutsideCameraBounds(*(s32 *)(work + 8), *(s32 *)(work + 0xC)) == 1) {
        _call_via_r1(obj, *(void **)(obj + 0x24));
        return;
    }

    *(s32 *)(obj + 0x14) = 0x086630E8;
    do { *(u16 *)(obj + 0x22) = *(u16 *)(obj + 0x22) + 1; } while (0);
    *(u8 *)(obj + 0x19 + *(s16 *)(obj + 0x22) * 2) =
        *(u8 *)(obj + 0x19 + *(s16 *)(obj + 0x22) * 2) + 1;
    _call_via_r1(obj, *(void **)(*(s32 *)(obj + 0x14) + *(u8 *)(obj + 0x18 + *(s16 *)(obj + 0x22) * 2) * 4));
    *(u16 *)(obj + 0x22) = *(u16 *)(obj + 0x22) - 1;

    if (*(u16 *)(obj + 2) & 0x8000)
        return;

    do { do { stepAnimationTrack(owner, anim); } while (0); } while (0);
    advanceMotion(work, 0x16C1);

    if (*(u16 *)(obj + 0x84) & 1) {
        if (*(s32 *)(0x02027898) & 1)
            *(u8 *)(owner + 0x2A) |= 0x40;
        else
            *(u8 *)(owner + 0x2A) &= 0xBF;
    }

    *(s32 *)(owner + 0x14) = *(s32 *)(work + 8)
        - ((*(s32 *)(0x02023108 + ((*(u8 *)(0x02027898) + 1) * 64)) + 0x8000) & 0xFFFF0000);
    *(s32 *)(owner + 0x18) = *(s32 *)(work + 0xC)
        - ((*(s32 *)(0x0202310C + ((*(u8 *)(0x02027898) + 1) * 64)) + 0x8000) & 0xFFFF0000);
}
