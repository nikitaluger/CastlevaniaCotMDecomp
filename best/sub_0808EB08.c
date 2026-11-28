extern u8 *allocSpriteObject(void);
extern s32 allocWorkSlot(u8 *, s32, s32, s32);
extern s32 sub_0808F040(s32);
extern u8 *allocMotionTracker(void);
extern u8 *allocEffectPart(void);
extern s32 _call_via_r1(s32, s32);
extern s32 _call_via_r2(s32, s32, s32);
extern void sub_0808EE90(void);
extern void sub_0808EEC9(void);
extern u8 gMainWorkspace[];
extern u8 gCameraState[];
extern u32 D_0866F8E4[];
extern u16 D_08100330[];
extern s32 gMainObjTimerCallbacks;

void sub_0808EB08(u8 *entity)
{
    u8 *source;
    u8 *sprite;
    u8 *work;
    u8 *stateTail;
    s16 *params;
    s16 *params_1;
    u32 idx;
    u32 xAdj;
    u32 yAdj;
    s32 check;
    s32 slot_1;
    s32 slot_2;
    s32 slot_3;
    u8 command;
    s32 *callbacks;
    s32 zero;

    source = *(u8 **)(entity + 0xAC);
    sprite = allocSpriteObject();
    if (sprite == 0)
        goto fail;
    *(u32 *)(entity + 0x38) = (u32)sprite;
    allocWorkSlot(entity, 0, 0x44, 0);
    work = *(u8 **)(entity + 0x3C);
    if (work == 0)
        goto fail;
    *(u32 *)(work + 0x24) = *(u32 *)(entity + 0x24);
    *(u32 *)(entity + 0x24) = (u32)sub_0808EE90;
    params_1 = *(s16 **)(source + 4);
    *(u32 *)(work + 8) = (u32)((s32)params_1[0] << 16);
    *(u32 *)(work + 0xC) = (u32)((s32)params_1[1] << 16);
    {
        u16 flags = *(u16 *)sprite | *(u16 *)(gMainWorkspace + 0x18C2);
        zero = 0;
        *(u16 *)sprite = flags;
    }
    *(u32 *)(sprite + 0x1C) = 0x8000000C;
    idx = *(u8 *)(gMainWorkspace + 0x18A8);
    xAdj = *(u32 *)(gCameraState + 0x1278 + (idx + 1) * 64);
    *(u32 *)(sprite + 0x14) = *(u32 *)(work + 8) - ((xAdj + 0x8000) & 0xFFFF0000);
    yAdj = *(u32 *)(gCameraState + 0x127C + (idx + 1) * 64);
    *(u32 *)(sprite + 0x18) = *(u32 *)(work + 0xC) - ((yAdj + 0xFFFF8000) & 0xFFFF0000);
    stateTail = work + 0x34;
    check = sub_0808F040(*(s32 *)(sprite + 0x18));
    *(u32 *)(work + 0x34) = (u32)check;
    if (check < 0)
        goto fail;
    *(u32 *)(stateTail + 4) = (u32)allocMotionTracker();
    if (*(u32 *)(stateTail + 4) == 0)
        goto fail;
    *(u8 *)(*(u8 **)(stateTail + 4) + 1) = 7;
    *(u16 *)(*(u8 **)(stateTail + 4) + 2) = (u16)zero;
    params = *(s16 **)(source + 4);
    *(u16 *)(*(u8 **)(stateTail + 4) + 4) = (u16)params[0];
    *(u16 *)(*(u8 **)(stateTail + 4) + 6) = (u16)(params[1] - 0xF);
    *(u16 *)(*(u8 **)(stateTail + 4) + 8) = 0x10;
    *(u16 *)(*(u8 **)(stateTail + 4) + 0xA) = 0x10;
    *(u32 *)(*(u8 **)(stateTail + 4) + 0xC) = (u32)entity;
    *(u32 *)(stateTail + 8) = (u32)allocEffectPart();
    if (*(u32 *)(stateTail + 8) == 0)
        goto fail;
    goto main;
fail:
    _call_via_r1((s32)entity, *(u32 *)(entity + 0x24));
    return;
main:
    *(u8 *)(*(u8 **)(stateTail + 8) + 1) = (u8)zero;
    *(u8 *)(*(u8 **)(stateTail + 8) + 2) = 8;
    *(u8 *)(*(u8 **)(stateTail + 4) + 3) = 1;
    *(u16 *)(*(u8 **)(stateTail + 4) + 4) = 0x30;
    *(u16 *)(*(u8 **)(stateTail + 4) + 6) = 0xB;
    *(u16 *)(*(u8 **)(stateTail + 4) + 8) = 8;
    *(u16 *)(*(u8 **)(stateTail + 4) + 0xA) = 0xFFFF;
    *(u16 *)(*(u8 **)(stateTail + 4) + 0xC) = 0xFFF0;
    *(u16 *)(*(u8 **)(stateTail + 4) + 0xE) = 0x64;
    *(u32 *)(*(u8 **)(stateTail + 8) + 0x10) = (u32)sprite;
    *(u16 *)(*(u8 **)(stateTail + 8) + 0x14) = (u16)zero;
    *(u16 *)(stateTail + 0xC) = (u16)zero;
    *(u16 *)(work + 4) = 0x10;
    {
        s32 check_a = *(s32 *)(work + 0x34);
        s32 check_b = *(s32 *)(work + 0x34);
        *(u32 *)(stateTail + 0x24) = *(u32 *)(D_0866F8E4 + check_a * 4);
        *(u16 *)(sprite + 0x28) = *(u16 *)(D_08100330 + check_b * 2);
    }
    *(u32 *)(entity + 0x9C) = (u32)sub_0808EEC9;
    *(u16 *)(entity + 2) |= 0x1000;
    slot_1 = *(s16 *)(entity + 0x22);
    *(u8 *)(entity + 0x19 + slot_1 * 2) = 0;
    callbacks = &gMainObjTimerCallbacks;
    _call_via_r2((s32)(entity + 0x18), (s32)(entity + 0x22), *callbacks);
    slot_2 = *(s16 *)(entity + 0x22);
    *(u8 *)(entity + 0x19 + slot_2 * 2) += 1;
    slot_3 = *(s16 *)(entity + 0x22);
    command = *(u8 *)(entity + 0x18 + slot_3 * 2);
    _call_via_r1((s32)entity, *(u32 *)(*(u32 *)(entity + 0x14) + command * 4));
}
