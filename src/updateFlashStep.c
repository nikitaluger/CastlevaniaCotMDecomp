/* Highlight/flash script step: counts the timer at work+0x18 down by 2 each frame,
 * drives the global gfx highlight color (gCrossfadeGfxState[2]) and crossfade weight ([3]),
 * and on expiry releases the two linked objects and advances the script. */
void sub_080C31E0(void *, void *);
void invokeScriptStep(void *, void *, s32);

extern u16 gCrossfadeGfxState[];

/**
 * Script step for a highlight/flash effect: ticks the flash timer down by two each frame, drives the
 * global crossfade colour and weight, and when it expires releases the two linked effects, resets the
 * step byte and advances the script.
 */
void updateFlashStep(u8 *self) {
    u8 *work;
    s32 flashTimer;

    work = *(u8 **)(self + 0x3C);
    flashTimer = *(s32 *)(work + 0x18);
    flashTimer -= 2;
    *(s32 *)(work + 0x18) = flashTimer;
    if (flashTimer < 0) {
        *(s32 *)(work + 0x18) = 0;
    }
    gCrossfadeGfxState[2] = 0x3F40;
    {
        s32 fadeLevel = *(s32 *)(work + 0x18);
        gCrossfadeGfxState[3] = (u16)(fadeLevel | ((0x10 - fadeLevel) << 8));
    }
    if (*(s32 *)(work + 0x18) == 0) {
        void *linkedEffect0 = *(void **)work;
        if (linkedEffect0 != 0) {
            sub_080C31E0(linkedEffect0, *(void **)((u8 *)linkedEffect0 + 0x24));
        }
        {
            void *linkedEffect1 = *(void **)(work + 4);
            if (linkedEffect1 != 0) {
                sub_080C31E0(linkedEffect1, *(void **)((u8 *)linkedEffect1 + 0x24));
            }
        }
        gCrossfadeGfxState[2] = 0xBF;
        *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
        {
            s32 *scriptTable = (s32 *)0x08671BB0;
            invokeScriptStep(self + 0x18, self + 0x22, *scriptTable);
        }
    }
}
