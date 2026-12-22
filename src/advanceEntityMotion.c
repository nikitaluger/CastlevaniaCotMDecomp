/* Advance an entity's scripted motion each frame: tick the periodic sound
 * counter, rotate its angle, count the timer down and restart the animation
 * script at zero, then apply the polar offset, advance the body, face the
 * sprite toward the target and run the per-frame motion callback. */
struct Motion { u8 _[0x2E]; u16 angle; s32 countdown; };
extern void advanceMotion(void *, s32);
extern void setPolarOffset(void *, u16, s32);
extern void setSpriteFacingToTarget(s32, s32);
extern void playSoundPeriodically(s32, u32 *, u32);
extern void advanceAnimScript(void *, void *, void *, void *);
extern void invokeScriptStep(void *, void *, s32);
extern u32 gScriptCallbackTable[];

void advanceEntityMotion(u8 *entity)
{
    s32 view;
    u8 *body;
    u8 *bodyData;
    struct Motion *motion;
    s32 remaining;
    u8 *animState;
    u32 *animScript;

    view = *(s32 *)(entity + 0x38);
    body = *(u8 **)(entity + 0x3C);
    bodyData = body + 0x34;
    motion = (struct Motion *)(body + 0x48);
    playSoundPeriodically(0x16B, body + 0x8C, 0xF);
    motion->angle += 0x100;
    remaining = motion->countdown + (s32)0xFFFFF800;
    motion->countdown = remaining;
    if (remaining <= 0) {
        motion->countdown = 0;
        *(u8 *)(entity + *(s16 *)(entity + 0x22) * 2 + 0x19) = 0;
        animScript = gScriptCallbackTable;
        animState = entity + 0x18;
        invokeScriptStep(animState, entity + 0x22, *animScript);
    }
    setPolarOffset(body, motion->angle, motion->countdown);
    advanceMotion(body, 0);
    setSpriteFacingToTarget(view, *(s32 *)(body + 8));
    advanceAnimScript(view, bodyData, body, motion);
}
