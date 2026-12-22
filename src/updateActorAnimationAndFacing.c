struct S_02025FF0_37588 { u8 _0x000[0x174C]; u32 targetX; u32 targetY; };
extern struct S_02025FF0_37588 gMainWorkspace;
s32 getAngleFromDelta(s32, s32);
s32 stepAnimationTrack(s32, void *);
s32 sub_08037724(s32, void *);
void invokeScriptStep(void *, void *, s32);

/* Advances the entity's animation and its part; when the current script step
 * reaches value 8 it aims the part at the room's target point, clears the
 * step byte and restarts the script step. */
/**
 * Per-frame actor update: advances the actor's animation track and its part's frame tiles, and when
 * the current script slot's step byte is 8, aims the part at the room target, clears the byte and
 * dispatches the next script step.
 */
void updateActorAnimationAndFacing(void *actor) {
    s32 animHandle = *(s32 *)((u8 *)actor + 0x38);
    u8 *state = *(u8 **)((u8 *)actor + 0x3C);
    u8 *animTrack;
    u8 *part;
    animTrack = state + 0x34;
    part = state + 0x48;
    stepAnimationTrack(animHandle, animTrack);
    sub_08037724(animHandle, part);
    if (*(u8 *)(((s16 *)((u8 *)actor + 0x22))[0] * 2 + (u8 *)actor + 0x19) == 8) {
        s32 deltaY = (s32)gMainWorkspace.targetY - *(s32 *)(state + 0xC);
        s32 deltaX = (s32)gMainWorkspace.targetX - *(s32 *)(state + 8);
        *(s32 *)(part + 4) = getAngleFromDelta(deltaY, deltaX);
        *((s8 *)(((s16 *)((u8 *)actor + 0x22))[0] * 2 + (u8 *)actor + 0x19)) = 0;
        {
            s32 *callbackTable = (s32 *)0x08671BB0;
            invokeScriptStep((u8 *)actor + 0x18, (u8 *)actor + 0x22, *callbackTable);
        }
    }
}
