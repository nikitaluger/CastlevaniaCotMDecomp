extern s32 _call_via_r1(u8 *, s32);
extern void sub_0808DBF8(s32, s32);

void sub_080AD6BC(u8 *obj)
{
    u8 *work;
    u8 *lay;
    u32 off;
    u32 cam;

    work = *(u8 **)(obj + 0x38);
    lay = *(u8 **)(obj + 0x3C);
    *(u32 *)(lay + 8) = *(u32 *)(obj + 0x5C);
    *(u32 *)(lay + 12) = *(u32 *)(obj + 0x6C);
    if (*(u8 *)(obj + 0x94) != 0) {
        if (*(u8 *)(obj + 0x90) != 0) {
            sub_0808DBF8(*(s32 *)(obj + 0x5C), 8);
        }
        _call_via_r1(obj, *(s32 *)(obj + 0x24));
        return;
    }
    if (*(u8 *)(obj + 0x90) == 0) {
        *(u8 *)(work + 0x2A) = *(u8 *)(work + 0x2A) & 0xBF;
        *(u8 *)(*(u32 *)(lay + 0x28) + 1) = 0;
        *(u8 *)(*(u32 *)(lay + 0x48) + 1) = 0;
        return;
    }
    *(u8 *)(work + 0x2A) = *(u8 *)(work + 0x2A) | 0x40;
    *(u8 *)(*(u32 *)(lay + 0x28) + 1) = 1;
    *(u8 *)(*(u32 *)(lay + 0x48) + 1) = 1;
    *(u16 *)(work + 8) = (u16)(0x02021E90u - *(u32 *)(obj + 0x7C));
    *(u16 *)(*(u32 *)(lay + 0x28) + 10) = (u16)((_call_via_r1((u8 *)(*(u32 *)(obj + 0x7C) + 0x4000), *(s32 *)0x08671BFC) * (s32)(s8)(*(u8 *)(0x08102297 + (*(u8 *)(obj + 0x4C) << 1)))) >> 16);
    *(u16 *)(*(u32 *)(lay + 0x28) + 12) = (u16)((_call_via_r1((u8 *)(*(u32 *)(obj + 0x7C) + 0x4000), *(s32 *)0x08671BFC) * (s32)(s8)(*(u8 *)(0x08102297 + (*(u8 *)(obj + 0x4C) << 1)))) >> 16);
    *(u16 *)(*(u32 *)(lay + 0x48) + 10) = (u16)((_call_via_r1((u8 *)(*(u32 *)(obj + 0x7C) + 0x4000), *(s32 *)0x08671BFC) * (s32)(s8)(*(u8 *)(0x08102298 + (*(u8 *)(obj + 0x4C) << 1)))) >> 16);
    *(u16 *)(*(u32 *)(lay + 0x48) + 12) = (u16)((_call_via_r1((u8 *)(*(u32 *)(obj + 0x7C) + 0x4000), *(s32 *)0x08671BFC) * (s32)(s8)(*(u8 *)(0x08102298 + (*(u8 *)(obj + 0x4C) << 1)))) >> 16);
    off = (u32)((*(u8 *)(0x02025FF0 + 0x18A8) + 1) << 6);
    cam = (*(u32 *)(0x02021E90 + 0x1278 + off) + 0x8000) & 0xFFFF0000;
    *(u32 *)(work + 20) = *(u32 *)(lay + 8) - cam;
    cam = (*(u32 *)(0x02021E90 + 0x127C + off) + 0xFFFF8000) & 0xFFFF0000;
    *(u32 *)(work + 24) = *(u32 *)(lay + 12) - cam;
}
