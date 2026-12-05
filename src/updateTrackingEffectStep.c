extern s32 getAngleFromDelta(s32, s32);
extern void setAnimationFrame(void *, void *, s32, s32);
extern void startScriptStep(void *, void *, s32);
struct S_02025FF0_174C { u8 _0[0x174C]; u32 x; u32 y; };
extern struct S_02025FF0_174C gMainWorkspace;
extern void *gScriptCmdCallbackTable;
struct Z { u32 w; u8 b; };

/* Animate the sprite (frame 0x0B until started, then 0x0E) and, when flag 1
 * is set, aim at the tracked point, apply the flag-based angle offset, fill
 * the spawn-parameter block, clear the step slot byte, and end the step via
 * the timer-callback handler. */
void updateTrackingEffectStep(u8 *actor)
{
    u8 *sprite;
    u8 *work;
    u8 *animArg;
    u8 *control;
    u16 *objFlags;
    s32 angle;
    s16 stepIndex;
    u8 *spawnParams;

    sprite = *((u8 **) (actor + 0x38));
    work = *((u8 **) (actor + 0x3C));
    animArg = work + 0x34;
    control = work + 0x48;
    if (*((s16 *) (control + 2)) == 0)
    {
        setAnimationFrame(sprite, animArg, 0x0B, 0);
        if (*((u8 *) animArg) & 2)
        {
            *((u16 *) (control + 2)) = 1;
        }
    }
    else
    {
        setAnimationFrame(sprite, animArg, 0x0E, 1);
    }
    objFlags = (u16 *) (actor + 0x6C);
    if (*objFlags & 1)
    {
        angle = getAngleFromDelta(((s32) gMainWorkspace.y) - (*((s32 *) (work + 0x0C))), ((s32) gMainWorkspace.x) - (*((s32 *) (work + 8))));
        if (*objFlags & 0x20)
        {
            angle += 0xC0 << 7;
        }
        else if (*objFlags & 0x40)
        {
            angle += 0xFFFFA000;
        }
        else
        {
            goto skip_mask;
        }
        angle &= 0xFFFF;
    skip_mask:
        {
            struct Z zero = {0, 0};
            u8 clearByte;
            spawnParams = control + 8;
            *((u32 *) (control + 8)) = 0xA0 << 10;
            *((u32 *) (spawnParams + 4)) = angle;
            *((u32 *) (spawnParams + 8)) = 0xA0 << 10;
            *((u32 *) (spawnParams + 0xC)) = 0xA0 << 10;
            *((u32 *) (spawnParams + 0x10)) = zero.w;
            *((u32 *) (spawnParams + 0x14)) = 0xD0 << 1;
            *((u32 *) (spawnParams + 0x1C)) = 0x5A;
            clearByte = zero.b;
            *((u16 *) (spawnParams + 0x1A)) = 0x0C;
            stepIndex = *((s16 *) (actor + 0x22));
            *((actor + (stepIndex * 2)) + 0x19) = clearByte;
        }
        {
            void **timerHandler = &gScriptCmdCallbackTable;
            startScriptStep(actor + 0x18, actor + 0x22, (s32) (*timerHandler));
        }
    }
}
