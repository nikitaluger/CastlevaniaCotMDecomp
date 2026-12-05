extern u8 *allocSpriteObject(void);
extern s32 allocWorkSlot(u8 *, s32, s32, s32);
extern s32 sub_0808F61C(s32);
extern u8 *allocMotionTracker(void);
extern u8 *allocEffectPart(void);
extern s32 sub_080C31E0(s32, s32);
extern s32 startScriptStep(s32, s32, s32);
extern void sub_0808F590(void *entity);
extern void sub_0808F5BC(void *entity);
extern u8 gMainWorkspace[];
extern u8 gCameraState[];
extern u32 D_0866F900[];
extern u16 D_08100338[];
extern s32 gScriptCmdCallbackTable;

void sub_0808F0C0(u8 *entity)
{
    u16 __repair_narrow_0;
    u8 *source;
    u8 *sprite;
    u8 *sprite_entry;
    u8 *work;
    u8 *stateTail;
    u8 *motion;
    u8 *effect;
    s16 *params;
    s16 *params_1;
    s32 check;
    u32 checkVal;
    u32 checkVal_1;
    s32 slot_1;
    s32 slot_2;
    s32 slot_3;
    u8 command;
    s32 *callbacks;
    s32 zero1;
    s32 zero2;
    u8 *ws;
    u32 off1;
    u32 off2;
    u8 *roomIndex;
    u8 *coordTable;
    u8 *coordXPtr;
    u32 tableIdx;
    u32 xoff;
    u32 yoff;
    u32 xAdj;
    u32 yAdj;
    s32 *__base_gScriptCmdCallbackTable;

    __base_gScriptCmdCallbackTable = &gScriptCmdCallbackTable;

    source = *(u8 **)(entity + 0xAC);
    sprite_entry = allocSpriteObject();
    if (sprite_entry == 0)
        goto fail;
    *(u32 *)(entity + 0x38) = (u32)sprite_entry;
    allocWorkSlot(entity, 0, 0x44, 0);
    do { work = *(u8 **)(entity + 0x3C); } while (0);
    if (work == 0)
        goto fail;
    *(u32 *)(work + 0x24) = *(u32 *)(entity + 0x24);
    *(u32 *)(entity + 0x24) = (u32)sub_0808F590 + 1;
    do { params_1 = *(s16 **)((*(u8 **)(entity + 0xAC)) + 4); } while (0);
    *(u32 *)(work + 8) = (u32)((s32)params_1[0] << 16);
    *(u32 *)(work + 0xC) = (u32)((s32)params_1[1] << 16);
    ws = gMainWorkspace;
    off1 = 0x18C2;
    {
        u16 flags;
        flags = *(u16 *)sprite_entry | *(u16 *)(ws + off1);
        zero1 = 0;
        do { zero2 = 0;
        zero1 += zero2; } while (0);
        *(u16 *)sprite = flags;
    }
    *(u32 *)(sprite + 0x1C) = 0x8000000C;
    do { coordTable = gCameraState; } while (0);
    off2 = 0x18A8;
    roomIndex = ws + off2;
    {
        u8 idx;
        idx = *(u8 *)roomIndex;
        tableIdx = ((u32)idx + 1) * 0x40;
        xoff = 0x1278;
        coordXPtr = coordTable + xoff;
        xAdj = *(u32 *)(coordXPtr + tableIdx);
    }
    *(u32 *)(sprite + 0x14) = *(u32 *)(work + 8) - ((xAdj + 0x8000) & 0xFFFF0000);
    {
        u8 idx;
        idx = *(u8 *)roomIndex;
        checkVal_1 = ((u32)idx + 1) * 0x40;
        yoff = 0x127C;
        do { do { coordTable += yoff; } while (0); } while (0);
        do { do { yAdj = *(u32 *)(coordTable + checkVal_1); } while (0); } while (0);
    }
    *(u32 *)(sprite + 0x18) = *(u32 *)(work + 0xC) - ((yAdj + 0xFFFF8000) & 0xFFFF0000);
    do { do { do { stateTail = work + 0x34; } while (0); } while (0); } while (0);
    check = sub_0808F61C(*(s32 *)(sprite + 0x18));
    *(u32 *)(work + 0x34) = (u32)check;
    if (check < 0)
        goto fail;
    checkVal = (u32)allocMotionTracker();
    *(u32 *)(stateTail + 4) = checkVal;
    if (checkVal == 0)
        goto fail;
    *(u8 *)(*(u8 * volatile *)(stateTail + 4) + 1) = 7;
    *(u16 *)(*(u8 * volatile *)(stateTail + 4) + 2) = (u16)zero2;
    do { do { params = *(s16 **)(source + 4); } while (0); } while (0);
    __repair_narrow_0 = (u16) params[0];
    *(u16 *)(*(u8 * volatile *)(stateTail + 4) + 4) = __repair_narrow_0;
    *(u16 *)(*(u8 * volatile *)(stateTail + 4) + 6) = (u16)(params[1] - 0xF);
    *(u16 *)(*(u8 * volatile *)(stateTail + 4) + 8) = 0x10;
    *(u16 *)(*(u8 * volatile *)(stateTail + 4) + 0xA) = 0x10;
    *(u32 *)(*(u8 * volatile *)(stateTail + 4) + 0xC) = (u32)entity;
    effect = allocEffectPart();
    *(u32 *)(stateTail + 8) = (u32)effect;
    if (effect == 0)
        goto fail;
    goto main;
fail:
    sub_080C31E0((s32)entity, *(u32 *)(entity + 0x24));
    return;
main:
    *(u8 *)(*(volatile u8 **)(stateTail + 8) + 1) = (u8)zero1;
    *(u8 *)(*(volatile u8 **)(stateTail + 8) + 2) = 8;
    *(u8 *)(*(volatile u8 **)(stateTail + 8) + 3) = 1;
    *(u16 *)(*(volatile u8 **)(stateTail + 8) + 4) = 0x30;
    *(u16 *)(*(volatile u8 **)(stateTail + 8) + 6) = 0xB;
    *(u16 *)(*(volatile u8 **)(stateTail + 8) + 8) = 8;
    *(u16 *)(*(volatile u8 **)(stateTail + 8) + 0xA) = 0xFFFF;
    *(u16 *)(*(volatile u8 **)(stateTail + 8) + 0xC) = 0xFFF0;
    *(u16 *)(*(volatile u8 **)(stateTail + 8) + 0xE) = 0x64;
    *(u32 *)(*(volatile u8 **)(stateTail + 8) + 0x10) = (u32)sprite;
    *(u16 *)(*(volatile u8 **)(stateTail + 8) + 0x14) = (u16)zero1;
    *(u32 *)(stateTail + 0xC) = (u32)zero2;
    *(u16 *)(work + 4) = 0x10;
    {
        u8 *tableA;
        tableA = D_0866F900;
        checkVal = (u32)*(s32 *)(work + 0x34);
        *(u32 *)(sprite + 0x24) = *(u32 *)(tableA + checkVal * 4);
    }
    {
        u8 *tableB;
        tableB = D_08100338;
        *(u16 *)(sprite + 0x28) = *(u16 *)(tableB + checkVal * 2);
    }
    *(u32 *)(entity + 0x9C) = (u32)sub_0808F5BC + 1;
    *(u16 *)(entity + 2) |= 0x1000;
    slot_1 = *(s16 *)(entity + 0x22);
    *(u8 *)(entity + 0x19 + slot_1 * 2) = (u8)zero1;
    callbacks = gScriptCmdCallbackTable;
    startScriptStep((s32)(entity + 0x18), (s32)(entity + 0x22), *callbacks);
    slot_2 = *(s16 *)(entity + 0x22);
    *(u8 *)(entity + 0x19 + slot_2 * 2) += 1;
    slot_3 = *(s16 *)(entity + 0x22);
    command = *(u8 *)(entity + 0x18 + slot_3 * 2);
    sub_080C31E0((s32)entity, *(u32 *)(*(u32 *)(entity + 0x14) + command * 4));
}
