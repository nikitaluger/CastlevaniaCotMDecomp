extern void setAnimationFrame(void *owner, void *anim, s32 a, s32 b);
extern s32 sub_08014A04(void *work, s32 a, s32 b, s32 c, s32 d);
extern s32 sub_080C364C(s32 a, s32 b);
extern s32 sub_080C31E0(s32 a, s32 b);
extern s32 sub_08014900(void *p);
extern s32 sub_08014A6C(void *work, s32 a, s32 b, s32 c);
extern void sub_08014B1C(void *work, void *p, s32 a, s32 b);
extern void sub_0801468C(void *owner, s32 a);
extern void sub_080C31E8(void *a, void *b, s32 c, s32 d);

void sub_08023398(void *arg0)
{
    u8 *obj = (u8 *)arg0;
    u8 *owner = *(u8 **)(obj + 0x38);
    u8 *work = *(u8 **)(obj + 0x3C);
    u8 *anim = work + 0x34;
    u8 *mover = work + 0x48;

    do { do { do { setAnimationFrame(owner, anim, 0, 1); } while (0); } while (0); } while (0);

    if (sub_08014A04(work, *(s32 *)(mover + 0x1C), *(s32 *)(mover + 0x20), 0x300000, 0x100000) == 1)
        *(u16 *)(mover + 0xC) = 1;

    do {
        if (*(u8 *)(anim + 1) == 1 && *(s32 *)(anim + 4) == 1)
            *(u16 *)(mover + 4) = 0;
    } while (0);

    *(s32 *)(mover + 0) = sub_080C31E0(sub_080C364C(*(s16 *)(mover + 4) << 16, 0x24), *(s32 *)0x08671BFC) << 1;
    *(u16 *)(mover + 4) = *(u16 *)(mover + 4) + 1;

    if (*(s16 *)(mover + 0xC) == 1) {
        if (sub_08014A6C(work, *(s32 *)(mover + 0x54), 0x2000, 0) == 1) {
            *(u8 *)(obj + 0x19 + *(s16 *)(obj + 0x22) * 2) = 0;
            sub_080C31E8(obj + 0x18, obj + 0x22, 0, *(s32 *)0x08671BD0);
        }
    } else if (sub_08014900(*(void **)(mover + 0x1C)) <= 0x6800FFFF) {
        *(u8 *)(obj + 0x19 + *(s16 *)(obj + 0x22) * 2) = 0;
        sub_080C31E8(obj + 0x18, obj + 0x22, 1, *(s32 *)0x08671BD0);
    } else {
        sub_08014B1C(work, mover + 0x50, *(s32 *)(mover + 0x1C), *(s32 *)(mover + 0x20));
        sub_0801468C(owner, *(s32 *)(mover + 0x54));
    }
}
