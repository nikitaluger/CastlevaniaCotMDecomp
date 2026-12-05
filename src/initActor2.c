extern void startEffectTimer(void *, s32, void *);
extern s32 stepDelayTimer(void *, void *);
extern void sub_080C31E0(void *, s32);
extern void startScriptStep(void *, void *, s32);
extern void releaseActorEffectParts(void);
extern u8 gMainWorkspace[];
extern u32 D_084E6478;
extern u32 D_084E64C0;
extern s32 gScriptCmdCallbackTable;

/* Initialize an actor: clear its motion state, install its update callback
 * and graphics data, seed its position from globals, then dispatch its
 * first animation step. */
/* Initialize an actor: clear its motion state, install its update callback and graphics data, seed its position from globals, then dispatch its first animation step. */ void initActor2(u8 *self) {
    u32 zero;
    u8 *object = *(u8 **)(self + 0x6C);
    u8 *state = object + 4;
    u8 *sprite = *(u8 **)(self + 0x38);
    zero = 0;

    *(u32 *)(state + 0x2C) = zero;
    *(u32 *)(state + 0x30) = zero;
    *(u32 *)(state + 0x34) = zero;
    *(u32 *)(state + 0x38) = zero;
    *(u32 *)(state + 0x3C) = zero;
    *(u32 *)(state + 0x18) = *(u32 *)(self + 0x24);
    *(u32 *)(self + 0x24) = (u32)&releaseActorEffectParts;
    *(u32 *)(sprite + 0x24) = (u32)&D_084E6478;
    {
        u8 *pos = object;
        pos += 0x20;
        startEffectTimer(pos, 0, &D_084E64C0);
        stepDelayTimer(pos, sprite);
    }
    {
        u8 *gGame = gMainWorkspace;
        *(s32 *)(object + 4) = *(s32 *)(gGame + 0x1728);
        *(s32 *)(state + 4) = *(s32 *)(gGame + 0x172C) + 0xFF800000;
    }
    *(u32 *)(state + 0x10) = zero;
    *(u32 *)(state + 0x54) = zero;
    *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = zero;
    {
        s32 *animCmd = &gScriptCmdCallbackTable;
        u8 *sequence = self;
        sequence += 0x18;
        startScriptStep(sequence, self + 0x22, *animCmd);
        *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) + 1;
        sequence += *(s16 *)(self + 0x22) * 2;
        {
            u8 animState = *sequence;
            sub_080C31E0(self, *(s32 *)(animState * 4 + *(u32 *)(self + 0x14)));
        }
    }
}
