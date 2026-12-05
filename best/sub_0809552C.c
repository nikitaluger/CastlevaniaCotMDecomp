extern s32 allocWorkSlot(u8 *, s32, s32, s32);
extern s32 sub_08007EA8(u16);
extern void spawnTilemapEffect(u8 *, s32, s32, u16);
extern void sub_080C31E0(void *, s32);
extern void sub_080C31E8(void *, void *, s32);
extern u8 gMainWorkspace[];
extern u8 gTilemapPages[];
extern s32 *gScriptCmdCallbackTable;
extern u8 D_08100A4C[];

void sub_0809552C(u8 *entity)
{
    u8 *info;
    u8 *motion;
    s16 *data;
    u32 newFlags;
    s32 zero;

    info = *(u8 **)(entity + 0xAC);
    allocWorkSlot(entity, 0, 0xC, 0);
    motion = *(u8 **)(entity + 0x3C);

    if (motion != 0) {
        data = *(s16 **)(info + 4);
        *(s32 *)motion = (s32)data[0] << 16;
        *(s32 *)(motion + 4) = (s32)data[1] << 16;
        *(u8 **)(motion + 8) = D_08100A4C + (*(u16 *)((u8 *)data + 6) << 3);

        if (sub_08007EA8(*(u16 *)(*(u8 **)(motion + 8) + 6)) != 0) {
            spawnTilemapEffect(gTilemapPages + (gMainWorkspace[0x18A8] << 6),
                         *(s32 *)motion >> 0x15,
                         (*(s32 *)(motion + 4) - 0x100000) >> 0x15,
                         *(u16 *)(*(u8 **)(motion + 8) + 0));
            spawnTilemapEffect(gTilemapPages + (gMainWorkspace[0x18A8] << 6),
                         *(s32 *)motion >> 0x15,
                         (*(s32 *)(motion + 4) + 0x100000) >> 0x15,
                         *(u16 *)(*(u8 **)(motion + 8) + 2));
            spawnTilemapEffect(gTilemapPages + (gMainWorkspace[0x18A8] << 6),
                         *(s32 *)motion >> 0x15,
                         (*(s32 *)(motion + 4) + 0x300000) >> 0x15,
                         *(u16 *)(*(u8 **)(motion + 8) + 4));
            do { sub_080C31E0(entity, *(s32 *)(entity + 0x24)); } while (0);
            return;
        }
    }

    newFlags = *(u16 *)(entity + 2) | 0x1000;
    zero = 0;
    *(u16 *)(entity + 2) = newFlags;
    *(u8 *)(entity + *(s16 *)(entity + 0x22) * 2 + 0x19) = zero;

    {
        s32 **slot = &gScriptCmdCallbackTable;
        startScriptStep(entity + 0x18, entity + 0x22, (s32)*slot);
    }

    *(u8 *)(entity + *(s16 *)(entity + 0x22) * 2 + 0x19) += 1;

    {
        s16 stepIndex = *(s16 *)(entity + 0x22);
        s32 stepOffset = stepIndex * 2;
        u8 *stepTable = entity + 0x18;
        u8 stepByte;
        stepTable += stepOffset;
        stepByte = *stepTable;
        sub_080C31E0(entity, *(s32 *)(*(u8 **)(entity + 0x14) + stepByte * 4));
    }
}
