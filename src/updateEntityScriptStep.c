extern struct { u8 _0[0x14ED]; u8 gameMode; } gMainWorkspace;
extern s32 gMenuScriptCallback;

s32 syncViewPosition(void *, void *);
void resetActionResultState(void *, void *, void *, void *);
void sub_0806C6B0(void *, void *, void *, void *);
u16 selectTileActionStep(void *, void *, void *, void *);
void _call_via_r3(void *, void *, s32, s32);

/* Entity script step: when the view syncs, clears the step counter, resets
 * action results, dispatches the step callback and runs the post-step update. */
void updateEntityScriptStep(u8 *entity) {
    u8 *comp = *(u8 **)(entity + 0x6C);
    u8 *ctx = comp + 4;
    u8 *state = *(u8 **)(entity + 0x38);
    u8 *out = ctx;

    if (syncViewPosition(out, out) == 0) {
        resetActionResultState(entity, state, out, out);
        if (gMainWorkspace.gameMode == 0xAA) {
            if (comp[0x12C] != 0) {
                s32 *hookSlot;
                entity[*(s16 *)(entity + 0x22) * 2 + 0x17] = 0;
                hookSlot = &gMenuScriptCallback;
                _call_via_r3(entity + 0x18, entity + 0x22, 0x29, *hookSlot);
            } else {
                s32 *hookSlot;
                entity[*(s16 *)(entity + 0x22) * 2 + 0x17] = 0;
                hookSlot = &gMenuScriptCallback;
                _call_via_r3(entity + 0x18, entity + 0x22, 0x24, *hookSlot);
            }
        } else {
            s32 *hookSlot;
            entity[*(s16 *)(entity + 0x22) * 2 + 0x17] = 0;
            hookSlot = &gMenuScriptCallback;
            _call_via_r3(entity + 0x18, entity + 0x22,
                         selectTileActionStep(entity, state, out, out), *hookSlot);
        }
        sub_0806C6B0(entity, state, ctx, out);
    }
}
