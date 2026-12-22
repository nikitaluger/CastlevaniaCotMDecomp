extern void updateActorWorldPosition(void *);
extern s32 updateObjectDisplayState(void *, void *);
extern void sub_08013C8C(void *, void *);
extern void uploadPendingSpriteGraphic(void *, s32);
extern void sub_080C31E0(void *, void *);
extern void invokeScriptStep(void *, void *, s32);
extern void _call_via_r3(void *, void *, s32, void *);
extern void setGameStatusBit(s32);
extern void sub_08097F88(s32, u16 *, u8 *, void *);
extern void updateSceneObjectFromActor(u16 *, u8 *, s32);
extern void updatePaletteBlocks(void *, void *);

extern u8 D_081021D8[];

void sub_080AAFD0(void *arg0) {
    u8 *sprite = *(u8 **)((u8 *)arg0 + 0x38);
    u8 *actor = *(u8 **)((u8 *)arg0 + 0x3C);
    u8 *entity = (u8 *)arg0;
    u8 *r8base = actor + 0x48;
    s32 state;
    u16 *temp;
    u16 upd1;
    s32 ctrlOffset;

    temp = (u16 *)sprite;
    state = (*temp & 0x0FFF); *temp = state | ((*(u16 *)(actor + 0x22) + 8) << 12);

    state = *(u8 *)(actor + 0x244);
    switch (((u8) state)) {
    case 0:
    case 1:
        sub_08097F88(3, (u16 *)sprite, actor, *(void **)(actor + 0x28));
        if (*(u8 *)(actor + 0x244) == 0) {
            if (*(u16 *)actor & 1) {
s32 __repair_branch_ctrlOffset_0;

                s32 *scriptData;
                

                state = 0;
                upd1 = (*(u16 *)actor) & 0xFFFE;
                *(u16 *)actor = upd1;
                *(u32 *)(actor + 0x18) = *(u32 *)(actor + 0x240);
                *(u8 *)(actor + 0x244) = 1;
                __repair_branch_ctrlOffset_0 = *(s16 *)(entity + 0x22) * 2;
                *(u8 *)((u32)__repair_branch_ctrlOffset_0 + (u32)entity + 0x1B) = ((u8) state);
                scriptData = (s32 *)0x08671BDC;
                _call_via_r3(entity + 0x18, entity + 0x22, 2, *scriptData);
            }
        }
        break;
    case 2:
    {
        u8 *tmp;

        sub_08097F88(0, (u16 *)sprite, actor, *(void **)(actor + 0x28));

        tmp = *(u8 **)((u8 *)r8base + 0x50);
        tmp = *(u8 **)(tmp + 0x30);
        tmp = *(u8 **)(tmp + 0x2C);
        tmp = *(u8 **)(tmp + 0x3C);
        sub_08097F88(1, (u16 *)sprite, actor, *(void **)(tmp + 0x28));

        tmp = *(u8 **)((u8 *)r8base + 0x50);
        tmp = *(u8 **)(tmp + 0x30);
        tmp = *(u8 **)(tmp + 0x3C);
        sub_08097F88(1, (u16 *)sprite, actor, *(void **)(tmp + 0x28));

        tmp = *(u8 **)((u8 *)r8base + 0x64);
        tmp = *(u8 **)(tmp + 0x3C);
        sub_08097F88(2, (u16 *)sprite, actor, *(void **)(tmp + 0x28));
        break;
    }
    default:
        break;
    }

    uploadPendingSpriteGraphic(entity, *(u32 *)(actor + 0x28));

    if (*(u16 *)actor & 1) {
        u8 *ctrlPtr;
        s32 *scriptData;
        u8 stepByte;

        updateActorWorldPosition(entity);
        setGameStatusBit(0xB8);
        *(u8 *)(*(u32 *)(actor + 0x28) + 1) = 0;
        ctrlOffset = *(s16 *)(entity + 0x22) * 2;
        *(u8 *)((u32)ctrlOffset + (u32)entity + 0x19) = 0;
        scriptData = (s32 *)0x08671BB0;
        ctrlPtr = entity + 0x18;
        invokeScriptStep(ctrlPtr, entity + 0x22, *scriptData);
        ctrlOffset = *(s16 *)(entity + 0x22) * 2;
        *(u8 *)((u32)ctrlOffset + (u32)entity + 0x19) = *(u8 *)((u32)ctrlOffset + (u32)entity + 0x19) + 1;
        ctrlOffset = *(s16 *)(entity + 0x22) * 2;
        ctrlPtr = entity + 0x18;
        ctrlPtr += ctrlOffset;
        stepByte = *ctrlPtr;
        sub_080C31E0(entity, *(void **)(stepByte * 4 + *(u32 *)(entity + 0x14)));
        return;
    }

    if (updateObjectDisplayState(sprite, actor) == 0) {
s32 __repair_branch_ctrlOffset_1;

        u8 *ctrlPtr;
        u8 stepByte;

        *(u32 *)(entity + 0x14) = 0x086700F8;
        *(u16 *)(entity + 0x22) = *(u16 *)(entity + 0x22) + 1;
        __repair_branch_ctrlOffset_1 = *(s16 *)(entity + 0x22) * 2;
        *(u8 *)((u32)__repair_branch_ctrlOffset_1 + (u32)entity + 0x19) = *(u8 *)((u32)__repair_branch_ctrlOffset_1 + (u32)entity + 0x19) + 1;
        __repair_branch_ctrlOffset_1 = *(s16 *)(entity + 0x22) * 2;
        ctrlPtr = entity + 0x18;
        ctrlPtr += __repair_branch_ctrlOffset_1;
        stepByte = *ctrlPtr;
        sub_080C31E0(entity, *(void **)(stepByte * 4 + *(u32 *)(entity + 0x14)));
        *(u16 *)(entity + 0x22) = *(u16 *)(entity + 0x22) - 1;
    }

    {
        u32 *tp = (u32 *)D_081021D8;
        u8 b = *(u8 *)(r8base + 0x1FC);
        updatePaletteBlocks((void *)tp[b], sprite);
    }
    sub_08013C8C(entity, sprite);
}
