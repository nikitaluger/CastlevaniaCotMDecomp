extern s32 _call_via_r1(u8 *, s32);
extern void spawnEffectAt(s32, s32);

typedef struct Rec_sub_080AD6BC_lay {
    u8 pad0[0x8];
    u32 m8;
    u32 mC;
    u8 pad10[0x18];
    u32 m28;
    u8 pad2C[0x1C];
    u32 m48;
} Rec_sub_080AD6BC_lay;
typedef struct Rec_sub_080AD6BC_work {
    u8 pad0[0x8];
    u16 m8;
    u8 padA[0xA];
    u32 m14;
    u32 m18;
    u8 pad1C[0xE];
    u8 m2A;
} Rec_sub_080AD6BC_work;
void sub_080AD6BC(u8 *obj_in)
{
  u8 * obj;
    Rec_sub_080AD6BC_work *work;
    Rec_sub_080AD6BC_lay *lay;
    u32 cam;
  u8 *sum;

    work = *(u8 **)(obj_in + 0x38);
    lay = *(u8 **)(obj_in + 0x3C);
    lay->m8 = *(u32 *)(obj_in + 0x5C);
  obj = obj_in;
  obj_in = 0;
    sum = obj + 0x6C;
    lay->mC = *(u32 *)sum;
    do { sum = obj + 0x4C;
    if (*(u8 *)(obj + 0x94) != 0) {
        if (*(u8 *)(obj + 0x90) != 0) {
            spawnEffectAt(*(s32 *)(obj + 0x5C), 8);
        }
        goto repair_exit;
    }
    if (*(u8 *)(obj + 0x90) == 0) {
        work->m2A = work->m2A & 0xBF;
        *(u8 *)(lay->m28 + 1) = 0;
        *(u8 *)(lay->m48 + 1) = 0;
        return;
    }
    work->m2A = work->m2A | 0x40;
    *(u8 *)(lay->m28 + 1) = 1;
    *(u8 *)(lay->m48 + 1) = 1;
    work->m8 = (u16)(0x02021E90u - *(u32 *)(obj + 0x7C));
    *(u16 *)(lay->m28 + 10) = (u16)((_call_via_r1((u8 *)(*(u32 *)(obj + 0x7C) + 0x4000), *(s32 *)0x08671BFC) * (s32)(s8)(*(u8 *)(0x08102297 + (*(u8 *)sum << 1)))) >> 16);
    *(u16 *)(lay->m28 + 12) = (u16)((_call_via_r1((u8 *)(*(u32 *)(obj + 0x7C) + 0x4000), *(s32 *)0x08671BFC) * (s32)(s8)(*(u8 *)(0x08102297 + (*(u8 *)(obj + 0x4C) << 1)))) >> 16);
    *(u16 *)(lay->m48 + 10) = (u16)((_call_via_r1((u8 *)(*(u32 *)(obj + 0x7C) + 0x4000), *(s32 *)0x08671BFC) * (s32)(s8)(*(u8 *)(0x08102298 + (*(u8 *)(obj + 0x4C) << 1)))) >> 16);
    *(u16 *)(lay->m48 + 12) = (u16)((_call_via_r1((u8 *)(*(u32 *)(obj + 0x7C) + 0x4000), *(s32 *)0x08671BFC) * (s32)(s8)(*(u8 *)(0x08102298 + (*(u8 *)(obj + 0x4C) << 1)))) >> 16); } while (0);
    cam = (*(u32 *)(0x02021E90 + 0x1278 + ((u32)((*(u8 *)(0x02025FF0 + 0x18A8) + 1) << 6))) + 0x8000) & 0xFFFF0000;
    work->m14 = lay->m8 - cam;
    cam = (*(u32 *)(0x02021E90 + 0x127C + ((u32)((*(u8 *)(0x02025FF0 + 0x18A8) + 1) << 6))) + 0xFFFF8000) & 0xFFFF0000;
    work->m18 = lay->mC - cam;
    return;
repair_exit:
    _call_via_r1(obj, *(s32 *)(obj + 0x24));
        return;
}
