extern void setObjectAnimationFrame(s32, s32, s16, s32);
extern void invokeScriptStep(void *, void *, s32);
extern s32 gScriptCallbackTable[];

struct S_02025FF0_93090 {
    u8 _0x000[0x10];
    u32 scriptValue;
    u8 _0x014[0x28];
    u16 mode;
};
extern struct S_02025FF0_93090 gMainWorkspace;
extern u8 gProximityAiAnimTable[];

/* Starts the animation for the current mode (unless mode 1 or an inactive
 * non-mode-2 state), records the script value and advances to the next step. */
/**
 * Script command that starts the entity's sprite animation for the current workspace mode (skipping
 * mode 1 and inactive non-mode-2 states), records the animation's script value and advances to the
 * next script step.
 */
void startAnimationForMode(void *entity) {
    u8 *entityBase = (u8 *)entity;
    u8 *sprite = *(u8 **)(entityBase + 0x38);
    u8 *animState = *(u8 **)(entityBase + 0x3C);
    u8 *animParams = animState + 0x1C;
    u16 mode = gMainWorkspace.mode;

    if (mode == 1) return;
    if (*(s16 *)(animState + 0x14) != 1 && mode != 2) return;

    {
        u8 *animTable = gProximityAiAnimTable;
        u32 animOffset = *(u32 *)animState << 2;
        animTable += 2;
        setObjectAnimationFrame((s32)sprite, (s32)animParams, *(s16 *)(animTable + animOffset), 0);
    }
    *(u16 *)(animState + 0x16) = 1;
    if (gMainWorkspace.mode != 2) {
        u32 scriptValue = *(u32 *)(*(u8 **)(animState + 0x18) + 4);
        if (scriptValue != 0) {
            gMainWorkspace.scriptValue = scriptValue;
        }
    }
    *(u8 *)(entityBase + *(s16 *)(entityBase + 0x22) * 2 + 0x19) = 0;
    {
        s32 *scriptHandlers = (s32 *)0x08671BB0;
        invokeScriptStep(entityBase + 0x18, entityBase + 0x22, *scriptHandlers);
    }
}
