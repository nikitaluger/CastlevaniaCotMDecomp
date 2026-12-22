extern void stepAnimationTrack(s32, void *);
extern void advanceMotion(void *, s32);
extern void applySpritePose(void *, s32);
extern void invokeScriptStep(void *, void *, s32);
extern void *gScriptCallbackTable;

/** Rise-and-fall object step: refresh the sprite animation and sound, integrate
 * the motion under gravity (-0xC00 per frame) plus the horizontal acceleration
 * from its pose block, and when the vertical velocity turns negative (apex),
 * record the height in the pose block, stop, and advance the script. */
void updateRiseAndFall(void *entity) {
    u8 *self = entity;
    s32 sprite;
    u8 *work;
    u8 *pose;
    u8 *anim;
    void **callback;
    sprite = *(s32 *)(self + 0x38);
    work = *(u8 **)(self + 0x3C);
    anim = work + 0x34;
    pose = work + 0x48;
    stepAnimationTrack(sprite, anim);
    applySpritePose(work, sprite);
    advanceMotion(work, 0);
    *(s32 *)(work + 0x14) += 0xFFFFF400;
    *(s32 *)(work + 0x10) += *(s32 *)(pose + 8);
    if (*(s32 *)(work + 0x14) < 0) {
        *(s32 *)(work + 0x48) = *(s32 *)(work + 0x0C);
        *(s32 *)(work + 0x14) = 0;
        ((u8 *)(self + (*(s16 *)(self + 0x22)) * 2))[0x19] = 0;
        callback = &gScriptCallbackTable;
        invokeScriptStep(self + 0x18, self + 0x22, (s32)*callback);
    }
}
