extern s32 divInt32(s32 a, s32 b);
extern s32 _call_via_r1(s32 arg, void *fn);
extern s32 _call_via_r3(void *a, void *b, s32 c, void *fn);
extern void invokeScriptStep(void *a, void *b, s32 c);

void sub_0803065C(u8 *obj)
{
    u8 *owner = *(u8 **)(obj + 0x38);
    u8 *work = *(u8 **)(obj + 0x3C);
    u8 *mover = work + 0x48;
    s32 *fn = (s32 *)0x08671BFC;
    u8 zero_copy;
    s32 flags;

    *(s32 *)(work + 8) = _call_via_r1(divInt32(*(s16 *)(mover + 2) << 15, *(s16 *)(mover + 0)), *fn)
        * (*(s32 *)(mover + 4) / 0x10000) + (*(s16 *)(obj + 0x4C) << 16);

    *(s32 *)(work + 0xC) = _call_via_r1(divInt32(*(s16 *)(mover + 2) << 16, *(s16 *)(mover + 0)), *fn)
        * (*(s32 *)(mover + 8) / 0x10000) + (*(s16 *)(obj + 0x54) << 16);
*(u16 *)(mover + 2) = *(u16 *)(mover + 2) + 1;

    fn = 0;

    if ((s16)*(u16 *)(mover + 2) <= *(s16 *)(mover + 0))
        return;

    __repair_rows: { flags = *(u16 *)(obj + 0x6C); }
if (0) goto __repair_rows;

    if (flags & 0x20) {
        *(u8 *)(obj + 0x19 + *(s16 *)(obj + 0x22) * 2) = 0;
        invokeScriptStep(obj + 0x18, obj + 0x22, *(s32 *)0x08671BB0);
    } else {
        zero_copy = 0;
        do { *(u8 *)(owner + 0x2A) &= 0xBF;
        *(u16 *)(obj + 0x6C) &= 0xFBFF; } while (0);
        *(u8 *)(obj + 0x19 + *(s16 *)(obj + 0x22) * 2) = zero_copy;
        _call_via_r3(obj + 0x18, obj + 0x22, 0, *(void **)0x08671BD0);
    }
}
