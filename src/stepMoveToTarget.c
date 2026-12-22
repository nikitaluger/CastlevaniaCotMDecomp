extern void stepAnimationTrack(void *a, void *b);
extern void setPolarOffset(void *a, s32 b, s32 c);
extern void advanceMotion(void *a, s32 b);
extern s32 getAngleFromDelta(s32 a, s32 b);
extern void invokeScriptStep(void *a, void *b, s32 c);

/* Shared globals at 0x02025FF0: a target world position used by movement
 * script steps (x at 0x174C, y at 0x1750). */
struct WorldTarget {
    u8 _0x000[0x174C];
    u32 targetX;
    u32 targetY;
};
extern struct WorldTarget gMainWorkspace;

/* Movement script step: animate the linked body, count down a remaining-distance
 * value, drive the body's velocity from its heading and speed and integrate its
 * position, then when the counter reaches zero aim toward the shared target and
 * advance the script. */
/**
 * Movement script step: animates the actor's linked body, counts down a remaining-distance value and
 * integrates the body's motion from its heading and speed. When the counter reaches zero it turns the
 * actor toward the shared target position and advances the script.
 */
void stepMoveToTarget(u8 *actor)
{
    u8 *animation = *(u8 **)(actor + 0x38);
    u8 *motion = *(u8 **)(actor + 0x3C);

    stepAnimationTrack(animation, motion + 0x34);

    *(s32 *)(actor + 0x6C) += 0xFFFFF800;
    if (*(s32 *)(actor + 0x6C) < 0)
        *(s32 *)(actor + 0x6C) = 0;

    setPolarOffset(motion, *(s32 *)(actor + 0x7C), *(s32 *)(actor + 0x6C));
    advanceMotion(motion, 0);

    if (*(s32 *)(actor + 0x6C) == 0) {
        s32 deltaY = (s32)gMainWorkspace.targetY - *(s32 *)(motion + 0x0C);
        s32 deltaX = (s32)gMainWorkspace.targetX - *(s32 *)(motion + 0x08);
        *(s32 *)(actor + 0x7C) = getAngleFromDelta(deltaY, deltaX);
        *(u8 *)(actor + *(s16 *)(actor + 0x22) * 2 + 0x19) = 0;
        {
            s32 *callbackTable = (s32 *)0x08671BB0;
            invokeScriptStep(actor + 0x18, actor + 0x22, *callbackTable);
        }
    }
}
