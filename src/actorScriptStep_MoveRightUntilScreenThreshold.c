void stepDelayTimer(void *, void *);
void startEffectTimer(void *, s32, void *);
void setSpriteScreenPosition(void *, void *);
void invokeScriptStep(void *, void *, s32);

/*
 * Moves the actor's position right by one pixel per frame, mirrors the sprite's
 * screen X into the main workspace, and when the screen X passes a threshold
 * starts an effect timer, sets workspace state to 2, clears the current script
 * step byte, and advances the script. Always ticks the delay timer and updates
 * the sprite screen position.
 */
void actorScriptStep_MoveRightUntilScreenThreshold(void *self)
{
    u8 *entity = (u8 *)self;
    u8 *work = *(u8 **)(entity + 0x6C);
    u8 *pos = work + 4;
    u8 *sprite = *(u8 **)(entity + 0x38);
    u8 *game = (u8 *)0x02025FF0;

    *(s32 *)(game + 0x38) = *(s32 *)(sprite + 0x14);
    *(s32 *)(work + 4) += 0x10000;

    if (*(s32 *)(sprite + 0x14) > 0x67FFFF)
    {
        s32 *scriptCallback;

        startEffectTimer(work + 0x20, 0, (void *)0x08500D48);
        *(s32 *)(game + 0x1C) = 2;
        *(u8 *)(entity + *(s16 *)(entity + 0x22) * 2 + 0x19) = 0;
        scriptCallback = (s32 *)0x08671BB0;
        invokeScriptStep(entity + 0x18, entity + 0x22, *scriptCallback);
    }

    stepDelayTimer(work + 0x20, sprite);
    setSpriteScreenPosition(sprite, pos);
}
