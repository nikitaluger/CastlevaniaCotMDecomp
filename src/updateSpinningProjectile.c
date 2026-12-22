extern void reverseProjectileDirection(void *);
extern void initProjectilePositionFromParams(void *, void *, void *, void *);
extern void sub_080C31E8(void *, void *, s32, s32);
extern u32 gScriptStepCallbacks; /* RAM script table */

/* Spinning projectile update: keeps advancing its spin angle during the first
 * 32 frames; on frame 47 it resets the frame counter, advances its RAM script,
 * reverses its travel direction, clears two object flags, then refreshes its
 * position and sprite from the parameter block. */
/**
 * Spinning projectile update: advances the spin angle during the first 32 frames, and on frame 47
 * resets the frame counter, advances its RAM script, reverses travel direction, clears two object
 * flags and refreshes its position and sprite from the parameter block.
 */
void updateSpinningProjectile(void *projectile)
{
    void *view;
    void *workState;
    u8 *workParams;
    s16 stepIndex;
    s32 stepOffset;
    u8 *stepPtr;

    view = *(void **)((u8 *)projectile + 0x38);
    workState = *(void **)((u8 *)projectile + 0x3C);
    workParams = (u8 *)workState + 0x48;

    stepIndex = *(s16 *)((u8 *)projectile + 0x22);
    if (*(u8 *)((u8 *)projectile + stepIndex * 2 + 0x19) <= 0x20) {
        *(u32 *)(workParams + 0x0C) += 0x800;
    }

    stepIndex = *(s16 *)((u8 *)projectile + 0x22);
    stepOffset = stepIndex * 2;
    stepPtr = (u8 *)stepOffset + (s32)(u8 *)projectile;
    if (stepPtr[0x19] == 0x2F) {
        u8 *flagPtr;
        s32 zero;

        stepPtr[0x19] = 0;

        {
            u32 *scriptHandlers = &gScriptStepCallbacks;
            u8 *stepBase = (u8 *)projectile + 0x18;
            u8 *stepIndexPtr = (u8 *)projectile + 0x22;
            sub_080C31E8(stepBase, stepIndexPtr, 1, *scriptHandlers);
        }
        reverseProjectileDirection(workParams);

        flagPtr = (u8 *)projectile + 0x8C;
        zero = 0;
        *flagPtr = (u8)zero;
        *(u8 *)(*(u8 **)((u8 *)projectile + 0x30) + 0x8C) = (u8)zero;
    }

    initProjectilePositionFromParams(projectile, view, workState, workParams);
}
