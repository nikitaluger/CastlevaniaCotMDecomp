extern s32 sub_08000E98(s32, void *, void *, s32, s32);
extern void sub_080C0574(void);
extern void sub_080C31E4(void *, void *, s32);

void sub_08005AF8(u8 *self)
{
    u8 *base;
    u16 *mmio;
    s32 zero;
    s32 zeroByte;
    s32 masked;
    s32 stackArg;
    s32 idx;
    
    u8 *p1278;
    u8 *p127C;
    u8 *p12B8;
    u8 *p12BC;

    mmio = (u16 *)0x03000830;
    *(u32 *)(base + 0x125C) = 0;
    base = (u8 *)0x02021E90;
    zero = 0;
    masked = *mmio & 0xF0FF;
    zeroByte = 0;
    *mmio = masked;
    masked = 0x93 << 5;
    *(u16 *)(base + masked) = 0xD8 << 8;
    *(u16 *)(base + (0x95 << 5)) = 0xF8 << 8;
    *(u16 *)(base + (0x99 << 5)) = zero;
    masked += 0x80;
    *(u16 *)(base + masked) = zero;
    *(u16 *)(base + 0x1262) = 0x84;
    masked -= 0x3E;
    *(u16 *)(base + masked) = 0x0484;
    p1278 = base + 0x1278;
    masked -= 0x26;
    p127C = base + masked;
    masked += 0x3C;
    p12B8 = base + masked;
    masked += 4;
    p12BC = base + masked;
    *(u32 *)p12BC = zero;
    *(u32 *)p12B8 = zero;
    *(u32 *)p127C = zero;
    *(u32 *)p1278 = zero;
    stackArg = 0x10;
    sub_08000E98(1, (void *)0x080C4866, (void *)0x06004000, 0x4640, stackArg);
    sub_08000E98(1, (void *)0x080C4694, (void *)(0xA0 << 0x13), 0xE9 << 1, stackArg);
    sub_08000E98(1, (void *)0x080C8EA6, (void *)(0xC0 << 0x13), 0xA0 << 3, stackArg);
    sub_08000E98(1, (void *)0x080C93A6, (void *)0x06002000, 0xA0 << 3, stackArg);
    *(u16 *)(mmio + 2) = 0xBF;
    *(u16 *)(mmio + 4) = stackArg;
    sub_080C0574();
    idx = (s16)*(s16 *)(self + 0x22) * 2;
    *(u8 *)(self + 0x19 + idx) = zeroByte;
    sub_080C31E4(self + 0x18, self + 0x22, *(s32 *)0x08671BB0);
}
