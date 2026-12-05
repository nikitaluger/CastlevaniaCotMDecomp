void sub_080B4D58(void *, void *);
void sub_08097F88(s32, void *, void *, void *);
void uploadPendingSpriteGraphic(void *, void *);
void updateActorWorldPosition(void *);
s32 setGameStatusBit(s32);
s32 updateObjectDisplayState(void *, void *);
void sub_08013C8C(void *, void *);
s32 sub_080C31E0(s32, s32);
void startScriptStep(void *, void *, u32);
void sub_080C31E8(void *, void *, s32, u32);
void scriptSetPairedActorPose(u8 *, u8 *, u8 *);
void restoreSpriteAttrNibbleOffset(void *);
extern u32 gScriptEventCallbackTable;
extern u32 gScriptCmdCallbackTable;

void sub_080B34C8(u8 *entity) {
    void *sprite;
    void *work;
    u8 *gfxInit;
    u8 *stateField48;
    u16 spriteAttrs;
    s32 handler;
    u16 upd1;

    sprite = *(void **)(entity + 0x38);
    work = *(void **)(entity + 0x3C);
    gfxInit = (u8 *)work + 0x34;
    stateField48 = (u8 *)work + 0x48;
    spriteAttrs = (*(u16 *)sprite & 0xFFF) | ((*(u16 *)((u8 *)work + 0x22) + 8) << 12);
    *(u16 *)sprite = spriteAttrs;
    sub_080B4D58(entity, stateField48);
    sub_08097F88(3, sprite, work, *(void **)((u8 *)work + 0x28));
    if (*(u8 *)((u8 *)work + 0x69) == 0 && (*(u16 *)work & 1)) {
        u32 *eventCallback;
        upd1 = *(u16 *)work;
        upd1 &= 0xFFFE;
        *(u16 *)work = upd1;
        *(u32 *)((u8 *)work + 0x18) = *(u32 *)(entity + 0x4c);
        *(u8 *)((u8 *)work + 0x69) = 2;
        {
            u8 *stepData = (u8 *)((u32)(*(s16 *)(entity + 0x22)) * 2 + (u32)entity);
            *(u8 *)(stepData + 0x1b) = 0;
        }
        eventCallback = (u32 *)&gScriptEventCallbackTable;
        sub_080C31E8(entity + 0x18, entity + 0x22, 6, *eventCallback);
    }
    uploadPendingSpriteGraphic(entity, *(void **)((u8 *)work + 0x28));
    uploadPendingSpriteGraphic(entity, *(void **)stateField48);
    if (*(u16 *)work & 1) {
        u32 *timerCallback;
        u8 *stepStream;
        updateActorWorldPosition(entity);
        setGameStatusBit(0xBA);
        *(u8 *)(*(u8 **)((u8 *)work + 0x28) + 1) = 0;
        *(u8 *)(*(u8 **)stateField48 + 1) = 0;
        {
            u8 *stepData = (u8 *)((u32)(*(s16 *)(entity + 0x22)) * 2 + (u32)entity);
            *(u8 *)(stepData + 0x19) = 0;
        }
        timerCallback = (u32 *)&gScriptCmdCallbackTable;
        stepStream = entity + 0x18;
        startScriptStep(stepStream, entity + 0x22, *timerCallback);
        {
            u8 *stepData = (u8 *)((u32)(*(s16 *)(entity + 0x22)) * 2 + (u32)entity);
            *(u8 *)(stepData + 0x19) = *(u8 *)(stepData + 0x19) + 1;
        }
        {
            u8 *script = (u8 *)((u32)(*(s16 *)(entity + 0x22)) * 2 + (u32)stepStream);
            u8 stateId = *script;
            handler = *(s32 *)((u32)(stateId * 4) + *(u32 *)(entity + 0x14));
        }
        sub_080C31E0((s32)entity, handler);
        return;
    }
    if (updateObjectDisplayState(sprite, work) == 0) {
        u8 *stepStream;
        u8 stateId;
        s32 stepOffset;
        *(u32 *)(entity + 0x14) = 0x0867035C;
        *(u16 *)(entity + 0x22) = *(u16 *)(entity + 0x22) + 1;
        {
            u8 *stepData = (u8 *)((u32)(*(s16 *)(entity + 0x22)) * 2 + (u32)entity);
            *(u8 *)(stepData + 0x19) = *(u8 *)(stepData + 0x19) + 1;
        }
        stepOffset = (s32)(s16)(*(s16 *)(entity + 0x22)) * 2;
        stepStream = entity;
        stepStream += 0x18;
        stepStream += stepOffset;
        stateId = *stepStream;
        sub_080C31E0((s32)entity, *(s32 *)((u32)(stateId * 4) + *(u32 *)(entity + 0x14)));
        *(u16 *)(entity + 0x22) = *(u16 *)(entity + 0x22) - 1;
    }
    scriptSetPairedActorPose(gfxInit, work, stateField48);
    restoreSpriteAttrNibbleOffset(sprite);
    sub_08013C8C(entity, sprite);
}
