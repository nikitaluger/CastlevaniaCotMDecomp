extern void invokeScriptStep(void *, void *, s32);
extern u32 D_08102064[];
extern s32 gScriptCallbackTable;

struct EffectState {
    u8 pad[0xEE];
    u8 selector;
    u8 pad2[0x39];
    s32 sequence;
    s32 counter;
};

/* Cycle the effect's selector byte: every 6 frames advance the sequence index
 * through the 4-entry ping-pong table (0,1,2,1) and copy its value into the
 * state; when the script step reads 0x48, reset it and advance the script. */
/**
 * Cycles the effect's selector byte every 6 frames through the ping-pong sequence 0,1,2,1 and, when
 * the current script step value reads 0x48, resets it and advances the script.
 */
void updateEffectSelector(void *entity) {
    struct EffectState *state = *(struct EffectState **)((u8 *)entity + 0x3C);
    s32 frameCount;

    frameCount = ++state->counter;
    if (frameCount == 6) {
        s32 sequenceIndex;
        state->counter = 0;
        sequenceIndex = ++state->sequence;
        if (sequenceIndex == 4) {
            state->sequence = 0;
        }
        state->selector = (u8)D_08102064[state->sequence];
    }
    if (*(u8 *)((u8 *)entity + *(s16 *)((u8 *)entity + 0x22) * 2 + 0x19) == 0x48) {
        s32 *callbackTable;
        *(u8 *)((u8 *)entity + *(s16 *)((u8 *)entity + 0x22) * 2 + 0x19) = 0;
        callbackTable = &gScriptCallbackTable;
        invokeScriptStep((u8 *)entity + 0x18, (u8 *)entity + 0x22, *callbackTable);
    }
}
