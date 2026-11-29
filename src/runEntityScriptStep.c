void stepAnimationTrack(void *, void *);
void advanceMotion(void *, u32);
s32 detectActorHit(void *, void *, void *);
void spawnContactEffectOnHit(void *, void *);
void updateActorWorldPosition(void *);
s32 updateObjectDisplayState(void *, void *);
void applySpritePaletteVariant(void *, void *);
void syncSpriteToWorldPosition(void *, void *);
s32 checkActorViewBounds(void *, void *);
void uploadPendingSpriteGraphic(void *, void *);
void _call_via_r1(s32, s32);
void _call_via_r3(void *, void *, u32, u32);

#define AI_SCRIPT_OPS 0x0866E56C   /* this variant's opcode jump table */
#define AI_SPECIAL_CALL_TABLE 0x08671BDC

/* Runs one step of an entity's behaviour script: handles contact/death flags,
 * dispatches the current opcode through the entity's handler table, then
 * advances the animation and syncs the sprite to the entity's world position. */
void runEntityScriptStep(void *entity) {
    void *parent;
    void *workState;
    u8 *animTrack;
    u8 *stepStream;
    u32 *specialCallTable;
    u8 *currentStep;
    u8 opcode;
    u32 handlerTable;
    s32 opcodeHandler;
    s32 stepOffset;

    parent = *(void **)((u8 *)entity + 0x38);
    workState = *(void **)((u8 *)entity + 0x3C);
    animTrack = (u8 *)workState + 0x34;
    if (checkActorViewBounds(parent, workState) == ENTITY_VIEW_CONTACT) {
        if (*(u8 *)((u32)(*(s16 *)((u8 *)entity + SCRIPT_STEP_INDEX_OFFSET)) * 2 + (u32)entity + 0x1A) != 0) {
            _call_via_r1((s32)entity, *(s32 *)((u8 *)entity + 0x24));
        }
        return;
    }
    applySpritePaletteVariant(entity, parent);
    if (detectActorHit(parent, workState, *(void **)((u8 *)workState + 0x28)) != 0)
        spawnContactEffectOnHit(entity, *(void **)((u8 *)workState + 0x28));
    uploadPendingSpriteGraphic(entity, *(void **)((u8 *)workState + 0x28));
    if (*(u16 *)workState & 1) {
        if (*(u8 *)((u32)(*(s16 *)((u8 *)entity + SCRIPT_STEP_INDEX_OFFSET)) * 2 + (u32)entity + 0x1A) != ENTITY_SCRIPT_SPECIAL_STEP) {
            updateActorWorldPosition(entity);
            *(u8 *)((u32)(*(s16 *)((u8 *)entity + SCRIPT_STEP_INDEX_OFFSET)) * 2 + (u32)entity + 0x1B) = 0;
            specialCallTable = (u32 *)AI_SPECIAL_CALL_TABLE;
            _call_via_r3((u8 *)entity + SCRIPT_STEP_BASE_OFFSET, (u8 *)entity + SCRIPT_STEP_INDEX_OFFSET, ENTITY_SCRIPT_SPECIAL_STEP, *specialCallTable);
        }
    }
    if (updateObjectDisplayState(parent, workState) == 0) {
        *(u32 *)((u8 *)entity + 0x14) = AI_SCRIPT_OPS;
        *(u16 *)((u8 *)entity + SCRIPT_STEP_INDEX_OFFSET) = *(u16 *)((u8 *)entity + SCRIPT_STEP_INDEX_OFFSET) + 1;
        currentStep = (u8 *)((u32)(*(s16 *)((u8 *)entity + SCRIPT_STEP_INDEX_OFFSET)) * 2 + (u32)entity);
        *(u8 *)(currentStep + 0x19) = *(u8 *)(currentStep + 0x19) + 1;
        stepOffset = (s32)(s16)(*(s16 *)((u8 *)entity + SCRIPT_STEP_INDEX_OFFSET)) * 2;
        stepStream = (u8 *)entity;
        stepStream += SCRIPT_STEP_BASE_OFFSET;
        stepStream += stepOffset;
        opcode = *stepStream;
        handlerTable = *(u32 *)((u8 *)entity + 0x14);
        opcodeHandler = *(s32 *)((u32)(opcode * 4) + handlerTable);
        _call_via_r1((s32)entity, opcodeHandler);
        *(u16 *)((u8 *)entity + SCRIPT_STEP_INDEX_OFFSET) = *(u16 *)((u8 *)entity + SCRIPT_STEP_INDEX_OFFSET) - 1;
        if (*(u16 *)((u8 *)entity + 2) & SCRIPT_OBJ_FLAG_SKIP_ANIM) return;
        stepAnimationTrack(parent, animTrack);
        advanceMotion(workState, 0);
    }
    syncSpriteToWorldPosition(entity, parent);
}
