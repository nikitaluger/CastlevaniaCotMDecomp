extern s32 sub_08013B5C(void *a, void *b);
extern void _call_via_r1(void *obj, s32 f);

void sub_080B6FCC(void *arg0)
{
    u8 *obj = (u8 *)arg0;
    u8 *a;
    u8 *b;
    s32 v;
    s16 slot;
    u8 command;

    a = *(u8 **)(obj + 0x38);
    b = *(u8 **)(obj + 0x3C);
    if ((u32)(*(u32 *)(b + 8) + 0x001FFFFF) > 0x02FEFFFF) {
        { _call_via_r1(obj, *(s32 *)(obj + 0x24)); return; }
    }
    v = *(s32 *)(b + 0x0C);
    if (v <= 0xFFE00000 || v > 0x021FFFFF) {
        { _call_via_r1(obj, *(s32 *)(obj + 0x24)); return; }
    }
    if (sub_08013B5C(a, b) != 0) {
        return;
    }

    *(u32 *)(obj + 0x14) = 0x086704A4;
    *(u16 *)(obj + 0x22) += 1;

    slot = *(s16 *)(obj + 0x22);
    *(u8 *)(obj + 0x19 + slot * 2) += 1;

    slot = *(s16 *)(obj + 0x22);
    {
        s32 off = slot * 2;
        u8 *addr = obj;
        addr += 0x18;
        addr = addr + off;
        command = *addr;
    }

    ((void (**)(void *))*(u32 *)(obj + 0x14))[command](arg0);

    *(u16 *)(obj + 0x22) -= 1;
    return;


    _call_via_r1(obj, *(s32 *)(obj + 0x24));
}
