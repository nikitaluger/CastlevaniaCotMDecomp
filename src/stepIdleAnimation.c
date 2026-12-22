extern u32 gScriptStepCallbacks[];

s32 scaleByRandom(s32);
void setAnimationFrame(s32, void *, u16, u8);
s32 absXFromFocus(s32);
s32 absYFromFocus(s32);
extern void _call_via_r3(void *, void *, s32, s32);

// Idle animator step: play frame 0 and decrement the pose countdown; when it
// expires, reset it randomly and, if work X/Y positions are in range, reset
// the script-step byte and dispatch via gScriptStepCallbacks, otherwise use countdown 8.
void stepIdleAnimation(u8 *arg0) {
    u8 *self = arg0;
    s32 sprite = *(s32 *)(self + 0x38);
    u8 *work = *(u8 **)(self + 0x3C);
    u8 *animator = work + 0x34;
    u8 *poseTimer = work + 0x48;
    s32 countdown;

    setAnimationFrame(sprite, animator, 0, 1);

    countdown = *(u16 *)(poseTimer + 2) - 1;
    *(u16 *)(poseTimer + 2) = countdown;
    if ((s32)(countdown << 16) <= 0) {
        *(u16 *)(poseTimer + 2) = scaleByRandom(0x33) + 0x64;
        if (absXFromFocus(*(s32 *)(work + 8)) <= 0x00800000 &&
            absYFromFocus(*(s32 *)(work + 0xC)) <= 0x00600000) {
            *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
            {
                u32 *callbackTable = gScriptStepCallbacks;
                _call_via_r3(self + 0x18, self + 0x22, 1, *callbackTable);
            }
        } else {
            *(u16 *)(poseTimer + 2) = 8;
        }
    }
}
