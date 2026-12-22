extern void setAnimationFrame(void *, void *, s32, s32);
extern s32 getSpriteFacingSign(void *);
extern u32 gActorStepHandlers[];

/**
 * Runs the current script step of an entity: resets its animation, sets its facing-dependent velocity,
 * installs the step handler table, then invokes the handler for the newly pushed step and pops back.
 */
void executeActorStepHandler(u8 *actor)
{
    u8 *sprite = *(u8 **)(actor + 0x38);
    u8 *work = *(u8 **)(actor + 0x3c);
    s32 facingSign;
    s16 stepIndex;
    u8 handlerIndex;
    u32 val;

    setAnimationFrame(sprite, work + 0x34, 0, 1);

    facingSign = getSpriteFacingSign(sprite);
    if (facingSign > 0)
        *(u32 *)(work + 0x10) = 0xFFFF0000;
    else
        *(u32 *)(work + 0x10) = 0x10000;
    *(u32 *)(actor + 0x14) = (u32)gActorStepHandlers;

    *(u16 *)(actor + 0x22) += 1;

    stepIndex = *(s16 *)(actor + 0x22);
    *(u8 *)(actor + 0x19 + stepIndex * 2) += 1;

    stepIndex = *(s16 *)(actor + 0x22);
    {
        s32 off = stepIndex * 2;
        u8 *p = actor;
        p += 0x18;
        p = p + off;
        handlerIndex = *p;
    }

    ((void (**)(void *))*(u32 *)(actor + 0x14))[handlerIndex](actor);

    *(u16 *)(actor + 0x22) -= 1;
}
