extern void sub_080C050C(s32);
extern void invokeScriptStep(void *, void *, s32);
extern s32 gScriptCallbackTable[];

struct S_02025FF0_1848 {
    u8 _0x000[0x1848];
    u32 flags;
};
extern struct S_02025FF0_1848 gMainWorkspace;

/* Counts down the effect's animation timer; on expiry clears its state, sets
 * up the four halfword animation parameters, plays sound 0x1BE, resets the
 * step byte and runs the next script command. */
/**
 * Counts down the entity's animation timer. On expiry it clears the animation state and the workspace
 * flags, writes the animation's display parameters, plays a sound, and runs the entity's next script
 * command.
 */
void updateAnimationTimer(void *entity) {
    u8 *entityBase = entity;
    u8 *animState = *(u8 **)(entityBase + 0x3C);
    s32 animTimer;
    u16 zero = 0;
    u16 negSix = 0xFFFA;
    if (animState) {
        animTimer = *(u16 *)(animState + 0x18) - 1;
        *(u16 *)(animState + 0x18) = animTimer;
    } else {
        animTimer = *(u16 *)(animState + 0x18) - 1;
        *(u16 *)(animState + 0x18) = animTimer;
    }
    if ((animTimer << 0x10) < 0) {
        *(u16 *)(animState + 0x16) = zero;
        gMainWorkspace.flags &= 0xB281FFFF;
        *(u16 *)(*(vu32 *)(animState + 4) + 6) = 10;
        *(u16 *)(*(vu32 *)(animState + 4) + 8) = 6;
        *(u16 *)(*(vu32 *)(animState + 4) + 0xA) = 4;
        *(u16 *)(*(vu32 *)(animState + 4) + 0xC) = negSix;
        sub_080C050C(0x1BE);
        *(u8 *)((*(s16 *)(entityBase + 0x22)) * 2 + entityBase + 0x19) = 0;
        {
            s32 *scriptHandlers = gScriptCallbackTable;
            invokeScriptStep(entityBase + 0x18, entityBase + 0x22, *scriptHandlers);
        }
    }
}
