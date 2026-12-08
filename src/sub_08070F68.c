extern s32 sub_0806D450(void *o, void *a, void *p);
extern void sub_0806D2F8(void *o, void *a);
extern void _call_via_r1(void *obj, s32 f);

void sub_08070F68(u8 *o)
{
    u8 *s;
    u8 *p;
    u8 *a;
    u8 *ws;

    s = *(u8 **)(o + 0x6C);
    p = s + 4;
    a = *(u8 **)(o + 0x38);
    if (sub_0806D450(o, a, p) > 0) {
        { _call_via_r1(o, *(s32 *)(o + 0x24)); return; }
    }
    *(u32 *)(a + 0x14) += 0xFFFC0000;
    *(u32 *)(a + 0x18) += 192 << 12;
    ws = (u8 *)0x02025FF0;
    if (*(u32 *)(ws + 0x14FC) != 0) {
        { _call_via_r1(o, *(s32 *)(o + 0x24)); return; }
    }
    if (*(u8 *)(ws + 0x173A) == 28) {
        { _call_via_r1(o, *(s32 *)(o + 0x24)); return; }
    }
    if (*(u8 *)(ws + 0x14ED) != 0) {
        goto body;
    }
    if (*(u32 *)(ws + 0x10) != 0) {
        { _call_via_r1(o, *(s32 *)(o + 0x24)); return; }
    }

body:
    sub_0806D2F8(o, a);
    return;


    _call_via_r1(o, *(s32 *)(o + 0x24));
}
