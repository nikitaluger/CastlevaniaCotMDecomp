extern void stepAnimationTrack(u32, u8 *);
extern void (*gScriptStepCallbacks)(void *, void *, s32);

/**
 * Steps an entity's animation track; when the animation ends (AnimTrack flag
 * bit 1) it bumps the part's frame counter, clears the current script step's
 * busy flag and re-runs that step with mode 2 on odd frames and 0 on even ones.
 */
void updateAnimationScriptStep(u8 *entity)
{
    u32 sprite;
    u8 *work;
    u8 *animation;
    u8 *part;
    s16 stepIndex;

    sprite = *(u32 *)(entity + 0x38);
    work = *(u8 **)(entity + 0x3C);
    animation = work + 0x34;
    part = work + 0x48;

    stepAnimationTrack(sprite, animation);

    if ((animation[0] & 2) != 0) {
        part[0x10]++;
        if (part[0x10] & 1) {
            stepIndex = *(s16 *)(entity + 0x22);
            entity[stepIndex * 2 + 0x19] = 0;
            gScriptStepCallbacks(entity + 0x18, entity + 0x22, 2);
        } else {
            stepIndex = *(s16 *)(entity + 0x22);
            entity[stepIndex * 2 + 0x19] = 0;
            gScriptStepCallbacks(entity + 0x18, entity + 0x22, 0);
        }
    }
}
