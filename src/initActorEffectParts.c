/* Initialize an actor's attached effect-parts block: clear its five part handles,
 * install the release handler and sprite attributes, position the parts from the
 * scroll table, set palette/work counters, then advance animation and dispatch
 * the actor's two step callbacks. */
extern u8 gCameraState[];                    /* scroll rows and input state */
extern u8 gMainWorkspace[];                  /* shared game-work buffer */
extern void startEffectTimer(void *, u32, void *);
extern void queuePaletteEffect(s32, s32, s32);
extern void invokeScriptStep(void *, void *, u32);
extern void _call_via_r1(void *, s32);

void initActorEffectParts(struct AttachedEffectEntity *entity)
{
    u8 *entityBytes = (u8 *)entity;
    u8 *parts = *(u8 **)(entityBytes + 0x6C);
    u8 *partData = parts + 4;
    u32 *sprite = *(u32 **)(entityBytes + 0x38);
    u32 zero = 0;
    u8 *gameWork;
    u8 *camera;
    u8 *scrollXRow;
    u8 *scrollYRow;
    u32 scrollIndex;
    u32 *timerCallbacks;
    u32 *stepHandlers;

    *(u32 *)(partData + 0x2C) = zero;
    *(u32 *)(partData + 0x30) = zero;
    *(u32 *)(partData + 0x34) = zero;
    *(u32 *)(partData + 0x38) = zero;
    *(u32 *)(partData + 0x3C) = zero;
    *(u32 *)(partData + 0x18) = *(u32 *)(entityBytes + 0x24);
    *(u32 *)(entityBytes + 0x24) = EFFECT_PARTS_RELEASE_CALLBACK;
    *(u32 *)((u8 *)sprite + 0x24) = EFFECT_SPRITE_ANIM_TABLE;
    startEffectTimer(parts + 0x20, 0, (void *)EFFECT_TIMER_SCRIPT_DATA);
    camera = gCameraState;
    gameWork = gMainWorkspace;
    scrollIndex = ((u32)gameWork[0x18A8] + 1) * 0x40;
    scrollXRow = camera + 0x1278;
    *(u32 *)(parts + 4) = *(u32 *)(scrollXRow + scrollIndex) + 0x780000;
    scrollIndex = ((u32)gameWork[0x18A8] + 1) * 0x40;
    scrollYRow = camera + 0x127C;
    *(u32 *)(partData + 4) = *(u32 *)(scrollYRow + scrollIndex) + 0xC00000;
    *(u32 *)(partData + 0x10) = 0x100;
    *(vu16 *)PALETTE_RAM = 0x190;
    queuePaletteEffect(0x40, 1, 3);
    if (*(s32 *)(gameWork + 0x1754) <= 0x100) {
        *(s32 *)(gameWork + 0x1754) = 0x101;
    }
    *(u32 *)(partData + 0x14) = 1;
    {
        u8 *frame = (u8 *) ((((s16) (*((s16 *) (((char *) entityBytes) + 0x22)))) * 2) + ((u32) entityBytes));
        frame[0x19] = zero;
    }
    timerCallbacks = (u32 *) MAIN_OBJ_TIMER_CALLBACK_TABLE;
    parts = entityBytes + 0x18; /* reused as the animation-step cursor */
    invokeScriptStep(parts, entityBytes + 0x22, *timerCallbacks);
    {
        u8 *frame = (u8 *) ((((s16) (*((s16 *) (((char *) entityBytes) + 0x22)))) * 2) + ((u32) entityBytes));
        frame[0x19] = frame[0x19] + 1;
    }
    parts = parts + (((s16) (*((s16 *) (((char *) entityBytes) + 0x22)))) * 2);
    {
        u8 slot = *parts;
        stepHandlers = *(u32 **) (((char *) entityBytes) + 0x14);
        _call_via_r1(entity, stepHandlers[slot]);
    }
}
