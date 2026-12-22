extern s32 getAngleFromDelta(s32, s32);
extern s32 getSpriteFacingSign(s32);
extern void setPolarOffset(u8 *, s32, s32);
extern void invokeScriptStep(u8 *, u8 *, u32);

struct CameraXY { u8 _0[0x174C]; s32 x; s32 y; };
extern struct CameraXY gMainWorkspace;

/* Computes the angle from the actor to the camera, clamps it to a facing-dependent range, and advances the script step. */ void updateAngleToCameraAndAdvance(u8 *self)
{
    u8 *moveState;
    u8 *work;
    s32 sprite;
    s32 angle;
    sprite = *(s32 *)(self + 0x38);
    work = *(u8 **)(self + 0x3C);
    moveState = work + 0x48;

    angle = getAngleFromDelta(gMainWorkspace.y - *(s32 *)(work + 0xC),
                              gMainWorkspace.x - *(s32 *)(work + 8)) & 0xFFFF;
    if (getSpriteFacingSign(sprite) < 0) {
        if (angle > 0x6000) {
            *(volatile u32 *)(moveState + 8) = 0x6000;
        } else if (angle <= 0x47FF) {
            *(volatile u32 *)(moveState + 8) = 0x4800;
        } else {
            *(volatile u32 *)(moveState + 8) = angle;
        }
    } else {
        if (angle <= 0x1FFF) {
            *(volatile u32 *)(moveState + 8) = 0x2000;
        } else if (angle > 0x3800) {
            *(volatile u32 *)(moveState + 8) = 0x3800;
        } else {
            *(volatile u32 *)(moveState + 8) = angle;
        }
    }
    setPolarOffset(work, *(volatile u32 *)(moveState + 8), 0x40000);
    *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
    {
        s32 *stepCallback = (s32 *)0x08671BB0;
        invokeScriptStep(self + 0x18, self + 0x22, *stepCallback);
    }
}
