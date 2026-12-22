extern void invokeScriptStep(void *, void *, s32);

/* Update an effect sprite's attributes and animation table from its script
 * step flag, then advance the script when the flag reaches 0x40. */
/**
 * Updates a crossfade sprite's OAM attributes and blend-register values from the current script step
 * timer, then advances the script when the timer reaches 0x40.
 */
void updateCrossfadeSprite(void *entity)
{
    u8 *scriptObj = entity;
    u8 *sprite = *(u8 **)(scriptObj + 0x38);
    u8 *stepBase;
    s32 zeroVal = 0;
    u16 blendAttr;
    u16 *crossfadeGfx;
    u8 stepTimer;
    u8 phase;

    if ((*(u8 *)((*(s16 *)(scriptObj + 0x22) * 2 + (s32)scriptObj) + 0x19) & 2) == 0)
        *(u16 *)sprite = (*(u16 *)sprite & 0xFFF) | 0xE000;
    *(u16 *)(sprite + 2) = zeroVal | (*(u16 *)(sprite + 2) | 0x400);
    crossfadeGfx = (u16 *)0x03000830;
    blendAttr = 0x3F40;
    crossfadeGfx[2] = blendAttr;
    stepTimer = *(u8 *)((*(s16 *)(scriptObj + 0x22) * 2 + (s32)scriptObj) + 0x19);
    phase = stepTimer >> 2;
    crossfadeGfx[3] = (phase << 8) | (0x10 - phase);
    *(u16 *)(sprite + 4) += 0x20;
    *(u16 *)(sprite + 6) -= 2;
    stepBase = (u8 *)(*(s16 *)(scriptObj + 0x22) * 2 + (s32)scriptObj);
    if (*(u8 *)(stepBase + 0x19) == 0x40)
    {
        *(u8 *)(stepBase + 0x19) = zeroVal;
        {
            s32 *scriptCallback = (s32 *)0x08671BB0;
            invokeScriptStep(scriptObj + 0x18, scriptObj + 0x22, *scriptCallback);
        }
    }
}
