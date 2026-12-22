/* Set up a scripted effect: clear its sub-object slots, install the cleanup
 * callback and sprite graphics, seed direction/velocity from global state,
 * then advance the script and dispatch its next opcode. */
struct S02025FF0_79970 {
    u8 _0[0x14EF];
    u8 f14EF;
    u8 _1[0x1728 - 0x14F0];
    u32 f1728;
    u32 f172C;
};
extern struct S02025FF0_79970 gMainWorkspace;

extern void startEffectTimer(void *, s32, void *);
extern void releaseActorEffectParts(void);
extern void sub_080C31E0(void *, s32);
extern void invokeScriptStep(void *, void *, s32);

/* Initializes a scripted effect actor: clears sub-slots, sets cleanup and timer/sprite setup, seeds motion from globals, then advances and runs the first script opcode. */ void initScriptedEffectActor(void *entity) {
    u8 *effectActor = *(u8 **)((u8 *)entity + 0x6C);
    u8 *effectWork = effectActor + 4;
    u8 *sprite = *(u8 **)((u8 *)entity + 0x38);
    s32 zeroVal = 0;
    u32 scriptIndex;

    *(u32 *)(effectWork + 0x2C) = zeroVal;
    *(u32 *)(effectWork + 0x30) = zeroVal;
    *(u32 *)(effectWork + 0x34) = zeroVal;
    *(u32 *)(effectWork + 0x38) = zeroVal;
    *(u32 *)(effectWork + 0x3C) = zeroVal;
    *(u32 *)(effectWork + 0x18) = *(u32 *)((u8 *)entity + 0x24);
    *(u32 *)((u8 *)entity + 0x24) = (u32)releaseActorEffectParts;
    {
        struct S02025FF0_79970 *globals = &gMainWorkspace;
        u8 kindByte = globals->f14EF;
        *(u8 *)(effectActor + 0x55) = kindByte;
        *(u32 *)(sprite + 0x24) = (u32)0x084DE7BC;
        startEffectTimer(effectActor + 0x20, 0, (void *)0x084DE890);
        *(u32 *)(effectWork + 0x54) = 0x1C;
        *(u32 *)(effectActor + 4) = globals->f1728;
        *(u32 *)(effectWork + 4) = globals->f172C + (u32)0xFFEC0000;
    }
    *(u32 *)(effectWork + 8) = (*(u16 *)(sprite + 2) & 0x10) ? (s32)0xFFFF0000 : 0x10000;
    *(u32 *)(effectWork + 0x0C) = (u32)0xFFFC0000;
    {
        scriptIndex = (u32)(2 * (s16)*(u16 *)((u8 *)entity + 0x22));
        *((u8 *)(scriptIndex + (u32)entity) + 0x19) = (u8)zeroVal;
        {
            void **scriptTableArg = (void **)0x08671BB0;
            u8 *scriptPc = (u8 *)entity + 0x18;
            invokeScriptStep(scriptPc, (u8 *)entity + 0x22, (s32)*scriptTableArg);
            {
                u8 *stepPtr = (u8 *)(scriptIndex + (u32)entity);
                scriptIndex = (u32)(2 * (s16)*(u16 *)((u8 *)entity + 0x22));
                stepPtr = (u8 *)(scriptIndex + (u32)entity);
                stepPtr[0x19] = (u8)(stepPtr[0x19] + 1);
            }
            scriptPc += 2 * (s16)*(u16 *)((u8 *)entity + 0x22);
            {
                u8 opcode = *scriptPc;
                sub_080C31E0(entity, *(s32 *)(*(u8 **)((u8 *)entity + 0x14) + 4 * opcode));
            }
        }
    }
}
