/*
 * Script step that polls resource 0x15B: while it reports loaded it does
 * nothing. Once it is gone and A or B is pressed, it clears the actor's work
 * flag and the step's companion flag byte, plays sound 0x159 and jumps the
 * script to step 0x10 through the callback table.
 */
extern s32 isResourceLoaded(u16 resource);  /* 1 when the resource is loaded */
extern void playSound(u16 sound);
extern void _call_via_r3(void *, void *, s32, s32);
extern u8 gCameraState[];

void scriptStepWaitForInput(void *actorPtr) {
    u8 *self = (u8 *)actorPtr;
    u8 *actorData = *(u8 **)(self + 0x3C);
    s32 resourceLoaded;
    u32 inputOffset = 0x146C;  /* pressed-key bits in the pad state: 1 = A, 2 = B */
    u16 pressedKeys;
    s32 *stepCallback;
    u32 bBit;

    resourceLoaded = isResourceLoaded(0x15B);
    if (resourceLoaded == 0) {
        pressedKeys = *(u16 *)(gCameraState + inputOffset);
        if ((1 & pressedKeys) || (bBit = 2, bBit &= pressedKeys, bBit)) {
            *(s8 *)(actorData + 0x635) = resourceLoaded;
            playSound(0x159);
            *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x17) = resourceLoaded;
            stepCallback = (s32 *)0x08671BD8;
            _call_via_r3(self + 0x18, self + 0x22, 0x10, *stepCallback);
        }
    }
}
