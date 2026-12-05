extern struct FixedEffectWorkspace gMainWorkspace;
extern struct ScriptedEffectKindEntry gEffectGfxTable[];
extern u8 gSpriteAnimDataTable[];
extern u16 gKind4CThrowableLayerAttrs[];
extern u32 gScriptCmdCallbackTable;
extern void *allocSpriteObject(void);
extern void allocWorkSlot(void *, s32, s32, s32);
extern void installUpdateHandler(void *, void *, void *);
extern s32 findKindIndex(s32);
extern void initSpriteGraphics(void *, void *, s32);
extern void setAnimationFrame(void *, void *, s32, s32);
extern void *allocEffectPart(void);
extern void sub_080C31E0(void *, void *);
extern void startScriptStep(void *, void *, s32);
extern void updateActorEffectSubObject(void);

struct EffectGfxEntry44 { u8 _0[8]; u16 gfxIndex; u16 palette; u8 _C[0x1C]; };

void sub_0809AD20(struct Kind59EffectActor *actor) {
    s32 sprite;
    struct FixedEffectState *state;
    u8 *animData;
    u16 *defaultParams;
    u32 slot;
    u8 *scriptSteps;
    void **scriptCallbacks;
    u8 *commandPtr;
    u8 zero;
    u16 upd1;

    sprite = (s32)allocSpriteObject();
    if (sprite == 0) goto fail;
    actor->sprite = (void *)sprite;
    allocWorkSlot(actor, 0, 0x50, 0);
    if (actor->work == NULL) goto fail;
    *((u32 *)(sprite + 0x1C)) = 0x08000009;
    state = (struct FixedEffectState *)actor->work;
    animData = ((u8 *)state) + 0x34;
    installUpdateHandler(actor, (u8 *)state, updateActorEffectSubObject);
    zero = 0;
    state->kind = 0x44;
    *((u32 *)((u8 *)state + 8)) = *((u32 *)((u8 *)actor + 0x4C));
    *((u32 *)((u8 *)state + 0xC)) = *((u32 *)((u8 *)actor + 0x5C));
    *((u32 *)((u8 *)state + 0x10)) = *((u32 *)((u8 *)actor + 0x6C)) * 5 << 14;
    *((u32 *)((u8 *)state + 0x14)) = 0xFFFF8000;
    slot = findKindIndex(0x44);
    state->animSlot = slot;
    if ((s16)slot < 0) goto fail;
    slot = state->animSlot;
    slot = slot << 6;
    slot = slot + 0x200;
    slot &= 0xFC0;
    *((u16 *)sprite) = slot;
    upd1 = *((u16 *)sprite);
    upd1 |= gMainWorkspace.gfxFlags;
    *((u16 *)sprite) = upd1;
    *((u16 *)(sprite + 4)) = 0x200;
    *((u16 *)(sprite + 6)) = 0x200;
    *((u16 *)(sprite + 2)) |= 0x400;
    initSpriteGraphics((void *)sprite, animData, (s32)(gSpriteAnimDataTable + state->kind * 12));
    setAnimationFrame((void *)sprite, animData, 0, 0);
    defaultParams = (u16 *)0x081017E0;
    state->spriteLayer = allocEffectPart();
    if (state->spriteLayer == NULL) goto fail;
    goto ok;
fail:
    sub_080C31E0(actor, actor->cleanup);
    return;
ok:
    state->spriteLayer->active = zero;
    state->spriteLayer->param2 = 8;
    state->spriteLayer->param3 = 1;
    state->spriteLayer->gfxIndex = ((struct EffectGfxEntry44 *)gEffectGfxTable)[state->kind].gfxIndex;
    state->spriteLayer->anim0 = defaultParams[0];
    state->spriteLayer->anim1 = defaultParams[1];
    state->spriteLayer->anim2 = defaultParams[2];
    state->spriteLayer->anim3 = defaultParams[3];
    state->spriteLayer->palette = ((struct EffectGfxEntry44 *)gEffectGfxTable)[state->kind].palette;
    state->spriteLayer->object = (void *)sprite;
    actor->flags |= 0x1000;
    {
        s16 stepIndex = actor->step;
        *((u8 *)(((u32)stepIndex * 2) + (u32)actor + 0x19)) = zero;
    }
    scriptCallbacks = &gScriptCmdCallbackTable;
    scriptSteps = ((u8 *)actor) + 0x18;
    startScriptStep(scriptSteps, ((u8 *)actor) + 0x22, (s32)(*scriptCallbacks));
    {
        s16 stepIndex = actor->step;
        *((u8 *)(((u32)stepIndex * 2) + (u32)actor + 0x19)) += 1;
        stepIndex = actor->step;
        commandPtr = scriptSteps + ((u32)stepIndex * 2);
        sub_080C31E0(actor, *((void **)(actor->scriptTable + ((*commandPtr) * 4))));
    }
}
