extern s32 scaleByRandom(s32);
extern s32 randomSignedOffset(s32);
extern void *spawnBudgetedEffect(s32, s32);
extern s32 sub_080C31E0(s32, s32);

/**
 * Spawns a budgeted sound effect and seeds its left/right pan gains and pitch
 * fields from the wave function selected in gTrigFuncTable (0x08671BFC), using
 * a random phase and a random volume scaled up from the caller's base values.
 */
void spawnRandomizedPanSound(s32 kind, u8 *spawnParams) {
    u8 *soundObject = spawnBudgetedEffect(kind, 0x189);
    s32 wavePhase;
    s32 secondPhase;
    s32 volumeScale;
    s32 *waveFuncTable;

    if (soundObject != NULL) {
        wavePhase = randomSignedOffset(0x4000);
        secondPhase = wavePhase + 0xC000;
        volumeScale = scaleByRandom(0x80000) + 0x180000;
        waveFuncTable = (s32 *)0x08671BFC;
        *(s32 *)(soundObject + 0x4C) = *(s32 *)(spawnParams + 0x08) + ((volumeScale >> 8) * (sub_080C31E0(wavePhase + 0x10000, *waveFuncTable) >> 8));
        *(s32 *)(soundObject + 0x5C) = *(s32 *)(spawnParams + 0x0C) + ((volumeScale >> 8) * (sub_080C31E0(secondPhase, *waveFuncTable) >> 8));
        *(s32 *)(soundObject + 0x6C) = secondPhase;
        *(s32 *)(soundObject + 0x7C) = volumeScale;
    }
}
