extern s32 randomSignedOffset(s32);
extern u32 scaleByRandom(u32);
extern s32 signedRemainder(s32, s32);
extern void spawnType207Effect();
extern void sub_0808E05C(s32, s32, s32, s32);
extern void startScriptStep(void *, void *, s32);
extern u32 gScriptCmdCallbackTable;
struct S_02025FF0_c { u8 _0[0x1898]; s32 v1898; };
extern struct S_02025FF0_c gMainWorkspace;

/* Spawns a projectile variant from the thread's work object with a random offset, then advances the step counter and fires the callback when it exceeds its limit. */ void spawnProjectileVariant(void *thread)
{
    void *work = *((void **) (((u8 *) thread) + 0x3C));
    s32 x = *((s32 *) (((u8 *) work) + 8)) + randomSignedOffset(0xC0000);
    s32 y = *((s32 *) (((u8 *) work) + 0xC)) + randomSignedOffset(0xC0000) + (s32) 0xFFF00000;
    s32 heading = (signedRemainder(gMainWorkspace.v1898, 5) - 2) << 15;
    s32 param = 0x8000 - scaleByRandom(0x20000);
    s16 stepIndex;
    u8 *opcodePtr;
    u32 *handlerAddr;

    if (gMainWorkspace.v1898 & 1) {
        spawnType207Effect(x, y, heading, param, 0x16C1, (s16) (gMainWorkspace.v1898 / 2 % 2), 8);
    } else {
        sub_0808E05C(x, y, (s16) (gMainWorkspace.v1898 / 2 % 2 + 5), 8);
    }
    stepIndex = *((s16 *) (((u8 *) thread) + 0x22));
    if (*((u8 *) ((((u8 *) thread) + (stepIndex * 2)) + 0x19)) > 0xA) {
        *((u8 *) ((((u8 *) thread) + (stepIndex * 2)) + 0x19)) = 0;
        handlerAddr = &gScriptCmdCallbackTable;
        startScriptStep(((u8 *) thread) + 0x18, ((u8 *) thread) + 0x22, *handlerAddr);
    }
}
