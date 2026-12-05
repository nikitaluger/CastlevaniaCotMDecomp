extern void startEffectTimer(void *a, s32 b, void *c);
extern void queuePaletteEffect(s32 a, s32 b, s32 c);
extern void sub_080C31E0(void *a, void *b);
extern void startScriptStep(void *a, void *b, void *c);
extern void releaseActorEffectParts(void);

extern u8 D_084F6938[];
extern u8 D_084F69AC[];
extern u32 gScriptCmdCallbackTable;

/* Initializes an entity's state and sprite: clears its timers, installs the
 * update callback and data tables, sets the palette, then advances the script
 * step and dispatches the matching callback. */
/* Initializes an entity's state and sprite variant: clears timers, installs update callback and data tables, sets palette, advances script step and dispatches callback. */ void initEntityStateAndSpriteAlt2(void *arg0)
{
    u8 *entity = (u8 *)arg0;
    u8 *state = *(u8 **)(entity + 0x6C);
    u8 *actor = state + 4;
    u8 *sprite = *(u8 **)(entity + 0x38);

    *(u32 *)(actor + 0x2C) = 0;
    *(u32 *)(actor + 0x30) = 0;
    *(u32 *)(actor + 0x34) = 0;
    *(u32 *)(actor + 0x38) = 0;
    *(u32 *)(actor + 0x3C) = 0;
    *(u32 *)(actor + 0x18) = *(u32 *)(entity + 0x24);
    *(void **)(entity + 0x24) = releaseActorEffectParts;
    *(void **)(sprite + 0x24) = D_084F6938;
    startEffectTimer(state + 0x20, 0, D_084F69AC);
    *(u32 *)(sprite + 0x14) = 0x00E80000;
    *(u32 *)(sprite + 0x18) = 0x00C00000;
    *(u32 *)(actor + 0x10) = 0x100;
    *(u16 *)0x05000000 = 0x5280;
    queuePaletteEffect(0x40, 1, 3);
    *(u32 *)(actor + 0x14) = 1;

    *(entity + *(s16 *)(entity + 0x22) * 2 + 0x19) = 0;
    {
        u32 *eventPtr = &gScriptCmdCallbackTable;
        u8 *stepBase = entity + 0x18;
        startScriptStep(stepBase, entity + 0x22, (void *)*eventPtr);
        {
            s16 step = *(s16 *)(entity + 0x22);
            (*(u8 *)(step * 2 + entity + 0x19))++;
            step = *(s16 *)(entity + 0x22);
            stepBase += step * 2;
            {
                u8 b = *stepBase;
                void **tbl = *(void ***)(entity + 0x14);
                sub_080C31E0(entity, tbl[b]);
            }
        }
    }
}
