void advanceAimMotionSequence(s32, void *, void *, void *);
void setPolarOffset(void *, s32, s32);
void advanceMotion(void *, s32);
void spawnTimedRandomEffect(u8, void *);
void invokeScriptStep(void *, void *, s32);
extern s32 gScriptCallbackTable;

/* Wind down a moving effect: advance its aim/step sequence, lower its speed by
 * 0x800 a frame down to zero, turn angle+speed into velocity, integrate the
 * position, tick the effect's sub-timer, and once the speed is zero clear the
 * phase byte and move on to the next script step. */
/**
 * Wind down a decelerating effect: advance its aim/motion sequence, lower its speed by 0x800 per frame
 * (clamped at zero), turn angle and speed into a velocity, integrate the position and tick the
 * effect's timed spawner. Once the speed reaches zero it clears the entity's phase byte and advances
 * the script.
 */
void updateDeceleratingEffect(void *arg0) {
    u8 *entity = (u8 *)arg0;
    s32 gfx = *(s32 *)(entity + 0x38);
    u8 *motion = *(u8 **)(entity + 0x3C);
    u8 *anim;
    u8 *aim;
    s32 speed;
    s32 *scriptTable;

    anim = motion + 0x34;
    aim = motion + 0x48;
    advanceAimMotionSequence(gfx, anim, motion, aim);
    speed = *(s32 *)(aim + 0x18) + 0xFFFFF800;
    *(s32 *)(aim + 0x18) = speed;
    if (speed < 0) {
        *(s32 *)(aim + 0x18) = 0;
    }
    setPolarOffset(motion, *(s32 *)(aim + 0x14), *(s32 *)(aim + 0x18));
    advanceMotion(motion, 0);
    spawnTimedRandomEffect(*(u8 *)(motion + 0x244), motion + 0x68);
    if (*(s32 *)(aim + 0x18) == 0) {
        *(u8 *)(entity + *(s16 *)(entity + 0x22) * 2 + 0x19) = 0;
        scriptTable = &gScriptCallbackTable;
        invokeScriptStep(entity + 0x18, entity + 0x22, *scriptTable);
    }
}
