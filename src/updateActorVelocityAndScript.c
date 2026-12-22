extern void setAnimationFrame(void *, void *, s32, s32);
extern void sub_080C31E0(void *, void *);
extern void invokeScriptStep(void *, void *, s32);

/**
 * Set this actor's horizontal velocity from its sprite facing bit (negative when
 * flipped), give it a fixed downward velocity, switch its animation to frame 3,
 * then advance the script step counter and dispatch the new step's handler.
 */
void updateActorVelocityAndScript(u8 *actor)
{
    u8 *sprite = *(u8 **)(actor + 0x38);
    u8 *motion = *(u8 **)(actor + 0x3C);
    u8 *animState = motion + 0x34;
    u8 *stepEntry;
    s32 velocityX;
    s32 *scriptCallbacks;

    velocityX = (*(u16 *)(sprite + 0x02) & 0x10) ? 0xFFFC0000 : (0x80 << 11);
    *(u32 *)(motion + 0x10) = velocityX;
    *(u32 *)(motion + 0x14) = 0xFFFF8000;
    setAnimationFrame(sprite, animState, 3, 0);
    *(u8 *)(actor + *(s16 *)(actor + 0x22) * 2 + 0x19) = 0;
    scriptCallbacks = (s32 *)0x08671BB0;
    stepEntry = actor + 0x18;
    invokeScriptStep(stepEntry, actor + 0x22, *scriptCallbacks);
    *(u8 *)(actor + *(s16 *)(actor + 0x22) * 2 + 0x19) += 1;
    stepEntry += *(s16 *)(actor + 0x22) * 2;
    sub_080C31E0(actor, *(void **)(*(u32 *)(actor + 0x14) + *(u8 *)stepEntry * 4));
}
