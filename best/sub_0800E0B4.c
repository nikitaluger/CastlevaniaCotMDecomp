extern void sub_08005E80(s32);
extern s32 getCharacterGraphicFlag(s8);
extern void loadCharacterGraphics(u8);
extern void sub_0805FDF0(void);
extern void sub_0805FE28(s32, s32);
extern void sub_080C31E4(void *, void *, s32);
extern void sub_080C31E8(void *, void *, s32, s32);

void sub_0800E0B4(void *arg0)
{
    u8 *self;
    u8 *menu;
    u8 *cursor;
    u8 *cam;
    u32 off1470;
    u32 off146C;
    u16 input;
    u16 flags;
    s8 old;
    u8 v;
    u32 slotOff;
    u8 *slot;
    u32 *callback;

    self = (u8 *)arg0;
    menu = (u8 *)0x020278D0;
    cursor = menu + 0xF7;
    old = *(s8 *)cursor;
    cam = (u8 *)0x02021E90;
    off1470 = 0x1470;
    input = *(u16 *)(cam + off1470);
    if ((input & 0xC0) != 0xC0) {
        if ((input & 0x40) != 0) *(u8 *)cursor = *(u8 *)cursor - 2;
        if ((*(u16 *)(cam + off1470) & 0x80) != 0) *(u8 *)cursor = *(u8 *)cursor + 2;
        *(u8 *)cursor = *(u8 *)cursor & 7;
    }
    input = 0x30 & input;
    if (input != 0x30 && input != 0) {
        v = *(u8 *)cursor;
        if ((v & 1) != 0) v = v - 1;
        else v = v + 1;
        *(u8 *)cursor = v;
    }
    if (*(s8 *)cursor != old) {
        sub_08005E80(0x139);
        loadCharacterGraphics(*(u8 *)cursor);
    }
    off146C = 0x146C;
    flags = *(u16 *)(cam + off146C);
    if (((s32) ((u16) ((flags & 2) << 16 >> 16))) != 0) {
        sub_08005E80(0x14F);
        *(u8 *)(menu + 0x64) = 0;
        slotOff = (*(s16 *)(self + 0x22)) * 2;
        slot = (u8 *)(slotOff + (u32)self);
        *(u8 *)(slot + 0x17) = 0;
        callback = (u32 *)0x08671BD8;
        sub_080C31E8(self + 0x18, self + 0x22, 0xE, *callback);
    } else if ((flags & 1) != 0 && getCharacterGraphicFlag(*(s8 *)cursor) != 0) {
        sub_08005E80(0x13B);
        sub_0805FDF0();
        sub_0805FE28(0, 2);
        slotOff = (*(s16 *)(self + 0x22)) * 2;
        slot = (u8 *)(slotOff + (u32)self);
        *(u8 *)(slot + 0x19) = (u8)((s32) ((u16) ((flags & 2) << 16 >> 16)));
        callback = (u32 *)0x08671BB0;
        sub_080C31E4(self + 0x18, self + 0x22, *callback);
    }
}
