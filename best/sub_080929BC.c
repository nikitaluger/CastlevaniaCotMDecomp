extern s32 allocWorkSlot(u8 *, s32, s32, s32);
extern s32 isGameStatusFlagSet(u16);
extern void spawnTilemapEffect(void *, s32, s32, u16);
extern void startScriptStep(void *, void *, s32);
extern void sub_080C31E0(void *, void *);
extern u8 gMainWorkspace[];
extern u8 gTilemapPages[];
extern u8 gScriptCmdCallbackTable[];
extern u8 D_08100640[];

void sub_080929BC(void *entity)
{
    u8 *self = (u8 *)entity;
    u16 *flags = *(u16 **)(self + 0xAC);
    void *motion;
    s32 zero;
    u32 newFlags;
    u8 *sprite;

    allocWorkSlot(self, 0, 0xC, 0);
    motion = *(void **)(self + 0x3C);

    if (motion != 0) {
        sprite = *(u8 **)((u8 *)flags + 4);
        *(s32 *)motion = (s32)*(s16 *)sprite << 16;
        *(s32 *)((u8 *)motion + 4) = (s32)*(s16 *)(sprite + 2) << 16;
        *(u8 **)((u8 *)motion + 8) = D_08100640 + (*(u16 *)(sprite + 6) << 3);

        if (isGameStatusFlagSet(*(u16 *)(*(u8 **)((u8 *)motion + 8) + 4)) != 0) {
            spawnTilemapEffect(gTilemapPages + (gMainWorkspace[0x18A8] << 6),
                         *(s32 *)motion >> 0x15,
                         (*(s32 *)((u8 *)motion + 4) - 0x100000) >> 0x15,
                         *(u16 *)(*(u8 **)((u8 *)motion + 8)));
            spawnTilemapEffect(gTilemapPages + (gMainWorkspace[0x18A8] << 6),
                         *(s32 *)motion >> 0x15,
                         (*(s32 *)((u8 *)motion + 4) + 0x100000) >> 0x15,
                         *(u16 *)(*(u8 **)((u8 *)motion + 8) + 2));
            sub_080C31E0(self, *(void **)(self + 0x24));
            return;
        }
    }

    newFlags = *(u16 *)(self + 2) | 0x1000;
    zero = 0;
    *(u16 *)(self + 2) = newFlags;
    *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = zero;

    {
        u8 *timerCallbacks = gScriptCmdCallbackTable;
        startScriptStep(self + 0x18, self + 0x22, *(s32 *)timerCallbacks);
    }

    *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) += 1;

    {
        s16 stepIndex = *(s16 *)(self + 0x22);
        s32 stepOffset = stepIndex * 2;
        u8 *stepTable = self + 0x18;
        u8 stepByte;
        stepTable += stepOffset;
        stepByte = *stepTable;
        sub_080C31E0(self, *(void **)(*(u8 **)(self + 0x14) + stepByte * 4));
    }
}
