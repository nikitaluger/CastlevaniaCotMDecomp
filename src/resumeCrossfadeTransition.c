void restoreCrossfadeGraphics(void *);
void createChildObject(void *, s32);
void sub_08061B4C(void *, s32, s32);
void invokeScriptStep(void *, void *, s32);

extern u32 gMainWorkspace[];

/* Restores the saved graphics state, then starts one of two transitions based
 * on the global mode byte before clearing the animation frame and playing the
 * effect. */
/**
 * Finishes a screen crossfade: restores the saved graphics state, then either starts a room transition
 * at the saved coordinates or spawns a child object depending on the global mode byte. Finally clears
 * the task's current script substate and runs the script step.
 */
void resumeCrossfadeTransition(void *task) {
    u8 *taskBytes = (u8 *)task;
    u32 modeOffset;
    u8 mode;
    s32 *callbackTable;

    restoreCrossfadeGraphics(task);

    modeOffset = 0x18C4;
    mode = *(u8 *)((u8 *)gMainWorkspace + modeOffset);
    switch (mode) {
    case 1: {
        s32 targetX;
        s32 targetY;
        u32 coordsOffset;
        coordsOffset = 0x1728;
        targetX = *(s32 *)((u8 *)gMainWorkspace + coordsOffset);
        targetY = *(s32 *)((u8 *)gMainWorkspace + coordsOffset + 4);
        sub_08061B4C(task, targetX, targetY);
        break;
    }
    case 2:
        createChildObject(task, 0x1A);
        break;
    default:
        break;
    }

    *(u8 *)(taskBytes + *(s16 *)(taskBytes + 0x22) * 2 + 0x19) = 0;
    callbackTable = (s32 *)0x08671BB0;
    invokeScriptStep(taskBytes + 0x18, taskBytes + 0x22, *callbackTable);
}
