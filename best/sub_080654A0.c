extern void _0806AB04(void *, void *, void *, void *);
extern u16 _0806BCD8(void *, void *, void *, void *);
extern s32 sub_08003740(void *, void *);
extern void sub_0806A7AC(void *, void *, s32);
extern void sub_0806A884(void *, void *);
extern s32 sub_0806C4B4(void *, void *);
extern void sub_0806C5EC(void *, void *, void *, void *);
extern void sub_0806C6B0(void *, void *, void *, void *);
extern void sub_0806E114(void *, s32, s32, s32);
extern void sub_080C31E8(void *, void *, s32, s32);

void sub_080654A0(u8 *self)
{
    u8 *source;
    u8 *work;
    u8 *sprite;
    u8 *gs;
    u8 *timer;
    u32 *callback;
    s32 result;
    s32 idx;
    u16 value;

    source = *(u8 **)(self + 0x6C);
    work = source + 4;
    sprite = *(u8 **)(self + 0x38);
    gs = (u8 *)0x02025368;
    if (sub_0806C4B4(work, work) != 0) {
        return;
    }
    sub_0806C5EC(self, sprite, work, work);
    *(s32 *)(work + 0x0C) = *(s32 *)(0x080E03C4 + 0x58 * *(s32 *)(work + 0x44));
    _0806AB04(self, sprite, work, work);

    if (*(s32 *)(0x02025FF0 + 0x24) != 0) {
        if ((*(u16 *)(gs + 0x3C0) & *(u16 *)(0x02025FF0 + 0x2A)) == 0) {
            goto afterBlock;
        }
    } else if ((*(u16 *)(gs + 0x3C0) & *(u16 *)(0x02021E90 + 0x146E)) == 0) {
        goto afterBlock;
    }
    if (*(s32 *)(work + 0x84) != 0) {
        *(u16 *)sprite = *(u16 *)sprite ^ 0x10;
        sub_0806A7AC(sprite, work, 0x1B);
        sub_0806E114(self, 6, *(s32 *)(source + 4), *(s32 *)(work + 4));
        idx = (*(s16 *)(self + 0x22)) * 2;
        *(u8 *)(self + idx + 0x19) = 0;
        callback = (u32 *)0x08671BD0;
        sub_080C31E8(self + 0x18, self + 0x22, 0, (s32)*callback);
    }
afterBlock:
    sub_0806A884(sprite, work);
    timer = work + 0x28;
    result = sub_08003740(timer, sprite);
    if (result == 0) {
        *(s32 *)(work + 0x0C) = result;
        sub_0806A7AC(sprite, work, 0x0A);
        sub_08003740(timer, sprite);
        idx = (*(s16 *)(self + 0x22)) * 2;
        *(u8 *)(self + idx + 0x17) = (u8)result;
        callback = (u32 *)0x08671BD8;
        sub_080C31E8(self + 0x18, self + 0x22, 3, (s32)*callback);
    }
    value = _0806BCD8(self, sprite, work, work);
    *(s32 *)(work + 0xC4) = value;
    if (value != 0) {
        sub_08003740(timer, sprite);
        idx = (*(s16 *)(self + 0x22)) * 2;
        *(u8 *)(self + idx + 0x17) = 0;
        callback = (u32 *)0x08671BD8;
        sub_080C31E8(self + 0x18, self + 0x22, *(s32 *)(work + 0xC4), (s32)*callback);
    }
    sub_0806C6B0(self, sprite, work, work);
}
