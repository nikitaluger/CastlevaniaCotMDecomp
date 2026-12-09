extern s32 divInt32(s32 a, s32 b);
extern s32 _call_via_r1(s32 arg, void *fn);
extern s32 _call_via_r3(void *a, void *b, s32 c, void *fn);
extern void startScriptStep(void *a, void *b, s32 c);

void sub_0803065C(u8 *obj)
{
    u8 *owner = *(u8 **)(obj + 0x38);
    u8 *work = *(u8 **)(obj + 0x3C);
    u8 *mover = work + 0x48;
    s32 *fn = (s32 *)0x08671BFC;
    u8 zero;
    s32 flags;

    *(s32 *)(work + 8) = _call_via_r1(divInt32(*(s16 *)(mover + 2) << 15, *(s16 *)(mover + 0)), *fn)
        * (*(s32 *)(mover + 4) / 0x10000) + (*(s16 *)(obj + 0x4C) << 16);

    *(s32 *)(work + 0xC) = _call_via_r1(divInt32(*(s16 *)(mover + 2) << 16, *(s16 *)(mover + 0)), *fn)
        * (*(s32 *)(mover + 8) / 0x10000) + (*(s16 *)(obj + 0x54) << 16);

    *(u16 *)(mover + 2) = *(u16 *)(mover + 2) + 1;

    if ((s16)*(u16 *)(mover + 2) <= *(s16 *)(mover + 0))
        return;

    zero = 0;
    do { flags = *(u16 *)(obj + 0x6C); } while (0);

    if (flags & 0x20) {
        *(u8 *)(obj + 0x19 + *(s16 *)(obj + 0x22) * 2) = zero;
        startScriptStep(obj + 0x18, obj + 0x22, *(s32 *)0x08671BB0);
    } else {
        *(u8 *)(owner + 0x2A) &= 0xBF;
        *(u16 *)(obj + 0x6C) &= 0xFBFF;
        *(u8 *)(obj + 0x19 + *(s16 *)(obj + 0x22) * 2) = zero;
        _call_via_r3(obj + 0x18, obj + 0x22, 0, *(void **)0x08671BD0);
    }
}
