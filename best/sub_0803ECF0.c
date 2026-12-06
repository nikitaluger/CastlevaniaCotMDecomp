extern s32 sub_080141AC(void *, void *);
extern s32 sub_08013558(void *, void *, void *);
extern void sub_080142FC(void *, void *);
extern void sub_08013CF4(void *, s32, s32);
extern void sub_08013EEC(void *);
extern void sub_0803F24C(void *);
extern s32 sub_08013B5C(void *, void *);
extern void sub_080113A8(void *, void *);
extern void sub_0801165C(void *, s32);
extern void sub_080C31E0(void *, s32);
extern void sub_080C31E8(void *, void *, s32, s32);

void sub_0803ECF0(u8 *self)
{
    u8 *sprite;
    u16 *attr;
    u8 *work;
    u8 *p34;
    u8 *p48;
    u8 *p28;
    u16 flags;
    s32 result;
    s32 idxSelf;
    u8 *slot;
    u8 *base;
    u8 *cam;
    u32 off18A8;
    u32 idx;
    s32 coord1;
    s32 coord2;
    s32 *handlers;
    u32 *callback;

    sprite = *(u8 **)(self + 0x38);
    work = *(u8 **)(self + 0x3C);
    p48 = work + 0x48;
    attr = *(u16 **)(self + 0xAC);
    p34 = work + 0x34;
    if (sub_080141AC(sprite, work) == 1) {
        return;
    }
    *(u16 *)sprite = (*(u16 *)sprite & 0xFFF) | ((*(u16 *)(work + 0x22) + 8) << 0xC);
    if ((*(u16 *)work & 1) != 0) {
        *(u8 *)(*(u8 **)(work + 0x28) + 1) = 0;
    } else {
        p28 = *(u8 **)(work + 0x28);
        *(u8 *)(p28 + 1) = *(u8 *)(p28 + 1) | 5;
    }
    p28 = *(u8 **)(work + 0x28);
    if (sub_08013558(sprite, work, p28) != 0) {
        flags = *(u16 *)work;
        if ((flags & 0xC) != 0) {
            *(u16 *)work = (flags & 0xFFF3) | 1;
        }
    }
    sub_080142FC(self, *(u8 **)(work + 0x28));
    idxSelf = (*(s16 *)(self + 0x22)) * 2;
    if ((*(u16 *)work & 1) != 0 && *(u8 *)(self + idxSelf + 0x1A) != 5) {
        p28 = *(u8 **)(work + 0x28);
        base = (u8 *)0x02025FF0;
        off18A8 = 0x18A8;
        idx = (*(u8 *)(base + off18A8) + 1) << 6;
        cam = (u8 *)0x02021E90;
        coord1 = *(s32 *)(cam + 0x1278 + idx);
        coord1 += (((s32)*(s16 *)(p28 + 0x30)) << 0x10) + 0x8000;
        coord2 = *(s32 *)(cam + 0x127C + idx);
        coord2 += (((s32)*(s16 *)(p28 + 0x32)) << 0x10) + (s32)0xFFFF8000;
        sub_08013CF4(work, coord1, coord2);
        sub_08013EEC(work);
        *attr |= 4;
        sub_0803F24C(self);
        *(u8 *)(self + idxSelf + 0x1B) = 0;
        callback = (u32 *)0x08671BDC;
        sub_080C31E8(self + 0x18, self + 0x22, 5, (s32)*callback);
    }
    if (sub_08013B5C(sprite, work) == 0) {
        *(s32 **)(self + 0x14) = (s32 *)0x0866E060;
        *(u16 *)(self + 0x22) = *(u16 *)(self + 0x22) + 1;
        idxSelf = (*(s16 *)(self + 0x22)) * 2;
        slot = self + 0x18 + idxSelf;
        *(u8 *)(slot + 0x19) = *(u8 *)(slot + 0x19) + 1;
        handlers = *(s32 **)(self + 0x14);
        result = *(u8 *)slot;
        sub_080C31E0(self, handlers[result]);
        *(u16 *)(self + 0x22) = *(u16 *)(self + 0x22) - 1;
        if ((*(u16 *)(self + 2) & 0x8000) == 0) {
            sub_080113A8(sprite, p34);
            sub_0801165C(work, 0);
            goto tail;
        }
    }
    goto tail;
tail:
    base = (u8 *)0x02025FF0;
    off18A8 = 0x18A8;
    idx = (*(u8 *)(base + off18A8) + 1) << 6;
    cam = (u8 *)0x02021E90;
    coord1 = *(s32 *)(cam + 0x1278 + idx) + 0x8000;
    coord1 &= (s32)0xFFFF0000;
    *(s32 *)(sprite + 0x14) = *(s32 *)(work + 8) - coord1;
    coord2 = *(s32 *)(cam + 0x127C + idx) + (s32)0xFFFF8000;
    coord2 &= (s32)0xFFFF0000;
    *(s32 *)(sprite + 0x18) = (*(s32 *)(work + 0xC) + *(s32 *)(p48 + 8)) - coord2;
}
