extern s32 scaleByRandom(s32);
extern s32 randomSignedOffset(s32);
extern void spawnType207Effect(s32, s32, s32, s32, s32, s32, s32);
extern void startScriptStep(void *, void *, s32);
extern s32 signedRemainder(s16, s32);
extern u8 D_081007D0[];
extern u32 gScriptCmdCallbackTable;

/* Selects an animation value from a table by index, periodically spawns a
 * child effect at a jittered position, then counts the timer down and advances
 * the script step when it underflows. */
/* Selects an animation value from a table by index, periodically spawns a child effect at a jittered position, then counts the timer down and advances the script step when it underflows. */ void tickEffectSpawner(u8 *arg0) {
    u8 *sprite;
    u8 *state;
    u8 *timerPtr;
    u8 *animTable;
    u8 *animPtr;
    s32 animIndex;
    s32 byteIndex;
    s16 phase;
    s32 spawnX;
    s32 spawnY;
    s32 spawnZ;
    s32 timer;
    u32 *eventPtr;

    sprite = *(u8 **)(arg0 + 0x38);
    state = *(u8 **)(arg0 + 0x3C);
    timerPtr = state + 0x34;
    animTable = D_081007D0;
    animIndex = *(s32 *)(state + 0x34);
    byteIndex = animIndex * 6;
    animPtr = animTable + 2;

    *(u16 *)(sprite + 0x28) = *(u16 *)(animPtr + byteIndex);
    phase = (s16)signedRemainder(*(s16 *)(timerPtr + 0x0C), 6);
    if (phase == 0) {
        spawnX = *(s32 *)(state + 8) + randomSignedOffset(0xE0000);
        spawnY = *(s32 *)(state + 0x0C) + randomSignedOffset(0x20000);
        spawnZ = scaleByRandom(0x8000) + 0x2000;
        spawnType207Effect(spawnX, spawnY, 0, spawnZ, 0x16C1, phase, 8);
    }
    timer = *(u16 *)(timerPtr + 0x0C) - 1;
    *(u16 *)(timerPtr + 0x0C) = timer;
    if ((timer << 16) <= 0) {
        *(u16 *)(timerPtr + 0x0C) = 0x10;
        *(u8 *)(arg0 + *(s16 *)(arg0 + 0x22) * 2 + 0x19) = 0;
        eventPtr = &gScriptCmdCallbackTable;
        startScriptStep(arg0 + 0x18, arg0 + 0x22, *eventPtr);
    }
}
