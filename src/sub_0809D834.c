extern void advanceAnimTrackByDelta(void *, void *, s32);
extern void startAnimationCAndCaptureFrame(void *, void *, void *);
extern void sub_080C31E8(void *, void *, s32, s32);
extern s32 gScriptStepCallbacks[];

void sub_0809D834(void *arg0)
{
    u8 *self = (u8 *)arg0;
    u8 *sprite = *(u8 **)(self + 0x38);
    u8 *work = *(u8 **)(self + 0x3C);
    u8 *anim = work + 0x34;
    u8 *action = work + 0x48;
    s32 v = *(u8 *)(work + 0x84) + 1;
    *(u8 *)(work + 0x84) = v;
    switch (v & 0x1f) {
    case 7:
    case 0x1f:
        *(s32 *)(work + 0xc) -= 0x20000;
        break;
    case 0xf:
    case 0x17:
        *(s32 *)(work + 0xc) += 0x20000;
        break;
    }
    advanceAnimTrackByDelta(sprite, anim, (s32)0xFFFF0000);
    if (anim[0] & 2) {
        startAnimationCAndCaptureFrame(sprite, anim, action);
        *(u8 *)(self + (*(s16 *)(self + 0x22) * 2) + 0x19) = 0;
        {
            s32 *dp = gScriptStepCallbacks;
            sub_080C31E8(self + 0x18, self + 0x22, 2, *dp);
        }
    }
}
