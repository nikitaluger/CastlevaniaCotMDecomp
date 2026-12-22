/* Advance a scripted effect's animation, apply frame-based X nudges, occasionally
 * spawn a particle, then count down and dispatch the next script step. */
s32 scaleByRandom(s32);
s32 randomSignedOffset(s32);
void spawnType211Effect(s32, s32, s32, s32, s32, s32);
void invokeScriptStep(void *, void *, s32);
s16 signedRemainder(s32, s32);
extern u8 gScriptedEffectAnimFrames[];

void updateScriptedEffectAnimStep(void *script) {
    void *scriptCtx = script;
    void *sprite = *((void **)((u8 *)script + 0x38));
    void *effect = *((void **)((u8 *)script + 0x3C));
    void *stateBase = (u8 *)effect + 0x48;
    u8 *animFrames;
    s32 spawnX, spawnY, spawnScale;
    s32 stepIndex;
    s32 timerValue;
    s32 *callbackTable;

    animFrames = gScriptedEffectAnimFrames;
    *((u16 *)((u8 *)sprite + 0x28)) = *(u16 *)(animFrames + *((s32 *)((u8 *)effect + 0x48)) * 4);
    {
        s32 flags = *(u16 *)((u8 *)stateBase + 0x14);
        if (!(flags & 3)) {
            *((s32 *)((u8 *)effect + 0x08)) = *((s32 *)((u8 *)effect + 0x08)) + 0x20000;
        }
    }
    {
        s32 timer = *(s16 *)((u8 *)stateBase + 0x14);
        s32 rounded = timer;
        if (timer < 0) rounded = timer + 3;
        if ((s16)(timer - ((rounded >> 2) << 2)) == 2) {
            *((s32 *)((u8 *)effect + 0x08)) = *((s32 *)((u8 *)effect + 0x08)) + (s32)0xFFFE0000;
        }
    }
    {
        s32 flags = *(u16 *)((u8 *)stateBase + 0x14);
        if (!(flags & 1)) {
            spawnX = *((s32 *)((u8 *)effect + 0x08)) + randomSignedOffset(0xE0000);
            spawnY = *((s32 *)((u8 *)effect + 0x0C)) + 0x40000;
            spawnScale = scaleByRandom(0x8000) + 0x2000;
            {
                s32 timer = *(s16 *)((u8 *)stateBase + 0x14);
                s32 bias = (u32)timer >> 31;
                s16 angle = signedRemainder((timer + bias) >> 1, 3);
                spawnType211Effect(spawnX, spawnY, 0, spawnScale, 0x16C1, (s32)angle << 16 >> 16);
            }
        }
    }
    timerValue = *(u16 *)((u8 *)stateBase + 0x14) - 1;
    *((u16 *)((u8 *)stateBase + 0x14)) = (u16)timerValue;
    if ((s32)(timerValue << 16) < 0) {
        *((u16 *)((u8 *)stateBase + 0x14)) = 8;
        stepIndex = *((s16 *)((u8 *)scriptCtx + 0x22)) * 2;
        *((u8 *)((u8 *)scriptCtx + stepIndex + 0x19)) = 0;
        callbackTable = (s32 *)0x08671BB0;
        invokeScriptStep((u8 *)scriptCtx + 0x18, (u8 *)scriptCtx + 0x22, *callbackTable);
    }
}
