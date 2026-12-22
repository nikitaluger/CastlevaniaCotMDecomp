extern s32 scaleByRandom(s32);
extern s32 randomSignedOffset(s32);
extern void spawnType207Effect(s32, s32, s32, s32, s32, s32, s32);
extern void invokeScriptStep(void *, void *, s32);
extern u8 D_08100818[];

/* Look up a value from D_08100818 into the FX object, spawn a randomly offset
 * effect when the timer's low two bits are clear, and tick a countdown that on
 * expiry resets itself, clears the script step byte and posts a message. */
/* Look up a value from the type-207 effect table into the FX object, spawn a randomly offset effect when the timer's low two bits are clear, and tick a countdown that on expiry resets itself, clears the script step byte and posts a message. */ void updateType207EffectEntity(u8 *entity)
{
    u8 *fxObject = *(u8 **)(entity + 0x38);
    u8 *state = *(u8 **)(entity + 0x3C);
    u8 *timerObj = state + 0x34;
    u8 *effectTable = D_08100818;
    s32 tableIndex = *(s32 *)(state + 0x34);
    s32 tableOffset = tableIndex * 8;
    s32 timerFlags;
    s32 *msgPtr;

    effectTable += 6;
    *(u16 *)(fxObject + 0x28) = *(u16 *)(effectTable + tableOffset);

    timerFlags = *(u16 *)(timerObj + 0xC);
    if ((timerFlags & 3) == 0) {
        s32 spawnX = *(s32 *)(state + 8) + randomSignedOffset(0xE0 << 12);
        s32 spawnY = *(s32 *)(state + 0xC) + randomSignedOffset(0x80 << 10);
        s32 spawnZ = scaleByRandom(0x80 << 8) + (0x80 << 6);
        spawnType207Effect(spawnX, spawnY, 0, spawnZ, 0xC0 << 6, 0, 8);
    }

    {
        s32 remaining = *(u16 *)(timerObj + 0xC);
        remaining = remaining - 1;
        *(u16 *)(timerObj + 0xC) = remaining;
        if ((remaining << 16) <= 0) {
            u32 stepAddr;
            *(u16 *)(timerObj + 0xC) = 4;
            stepAddr = *(s16 *)(entity + 0x22);
            stepAddr <<= 1;
            stepAddr += (u32)entity;
            *(u8 *)(stepAddr + 0x19) = 0;
            msgPtr = (s32 *)0x08671BB0;
            invokeScriptStep(entity + 0x18, entity + 0x22, *msgPtr);
        }
    }
}
