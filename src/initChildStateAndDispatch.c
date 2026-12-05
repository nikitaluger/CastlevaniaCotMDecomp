/* Initializes an entity's child state and graphic callback, copies a couple
   of global values into it, then dispatches the next behavior in its list. */
extern void releaseActorEffectParts(void);
extern void _call_via_r1(void *, void *);
extern void startScriptStep(void *, void *, void *);
extern void *gScriptCmdCallbackTable;
extern u8 gMainWorkspace[];

/* Initializes an entity's child state and graphic callback, copies global values into it, then dispatches the next behavior in its list. */ void initChildStateAndDispatch(u8 *entity)
{
    u8 *child;
    u8 *state;
    u8 *gfx;
    s32 zero;
    u8 *args;
    void **callbackPtr;
    s16 index;
    u8 *globals;

    child = *(u8 **)(entity + 0x6C);
    state = child + 4;
    gfx = *(u8 **)(entity + 0x38);

    zero = 0;
    *(s32 *)(state + 0x2C) = zero;
    *(s32 *)(state + 0x30) = zero;
    *(s32 *)(state + 0x34) = zero;
    *(s32 *)(state + 0x38) = zero;
    *(s32 *)(state + 0x3C) = zero;

    *(u32 *)(state + 0x18) = *(u32 *)(entity + 0x24);
    *(void **)(entity + 0x24) = &releaseActorEffectParts;
    *(u32 *)(gfx + 0x24) = 0x084EBCCC;

    *(u8 *)(gfx + 0x2A) &= 0xBF;

    globals = gMainWorkspace;
    *(u32 *)(child + 4) = *(u32 *)(globals + 0x14FC);
    *(u32 *)(state + 4) = *(u32 *)(globals + (0xA8 << 5));
    *(s32 *)(state + 0x54) = -1;

    index = *(s16 *)(entity + 0x22);
    *(u8 *)(entity + index * 2 + 0x19) = 0;

    callbackPtr = &gScriptCmdCallbackTable;
    args = entity + 0x18;
    startScriptStep(args, entity + 0x22, *callbackPtr);

    index = *(s16 *)(entity + 0x22);
    *(u8 *)(entity + index * 2 + 0x19) += 1;

    index = *(s16 *)(entity + 0x22);
    args = args + index * 2;
    _call_via_r1(entity, *(void **)(*(u8 **)(entity + 0x14) + *(u8 *)args * 4));
}
