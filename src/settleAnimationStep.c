void setAnimationFrame(void *, void *, s32, s32);
s32 divideInt(s32, s32);
void invokeScriptStep(void *, void *, s32);

/* Settle step: derive the sprite's countdown speed from the script step
 * (0xC00 / (step * 4)); once the speed drops to 0x20, clamp it, drop the actor
 * 16 pixels, start animation 0x2A and advance the script. */
/**
 * Settles an animation: it derives the sprite's countdown speed from the script step value (0xC00 /
 * (step * 4)) and, once the speed drops to 0x20 or below, clamps it, drops the actor 16 pixels, starts
 * animation 0x2A and advances the script.
 */
void settleAnimationStep(u8 *entity) {
    u8 *sprite = *(u8 **)(entity + 0x38);
    u8 *work = *(u8 **)(entity + 0x3C);
    u8 *animData = work + 0x34;
    s32 countdownSpeed;
    s32 *callbackTable;

    countdownSpeed = divideInt(0xC00, *(u8 *)(entity + *(s16 *)(entity + 0x22) * 2 + 0x19) * 4);
    *(u16 *)(sprite + 0x06) = countdownSpeed;
    if ((s16)countdownSpeed <= 0x20) {
        *(u16 *)(sprite + 0x06) = 0x20;
        *(u32 *)(work + 0x0C) += 0x100000;
        setAnimationFrame(sprite, animData, 0x2A, 0);
        *(u8 *)(entity + *(s16 *)(entity + 0x22) * 2 + 0x19) = 0;
        callbackTable = (s32 *)0x08671BB0;
        invokeScriptStep(entity + 0x18, entity + 0x22, *callbackTable);
    }
}
