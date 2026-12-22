/*
 * Actor script step: when the actor has fallen below the camera, start a
 * bounce (random horizontal scatter and upward speed from pickRandomBounceVelocity), set
 * the bounce angle from its facing, clear the step flag and go to step 1.
 */
extern void pickRandomBounceVelocity(void *, s32 *, s32 *);  /* random bounce velocities */
extern s32 getSpriteFacingSign(s32);  /* +1 when the sprite faces right, -1 when left */
extern void sub_080C31E8(void *, void *, s32, s32);

struct CameraY {
    u8 _pad[0x172C];
    s32 y;
};
extern struct CameraY gMainWorkspace;

/**
 * Actor script step that starts a bounce once the actor has fallen below the camera: it picks random
 * bounce velocities, sets the pose angle from the sprite's facing direction, clears the script step
 * flag and schedules step 1 through the step callback table.
 */
void stepActorBounce(u8 *actor) {
    s32 sprite = *(s32 *)(actor + 0x38);
    u8 *motion = *(u8 **)(actor + 0x3C);
    u8 *poseAttrs = motion + 0x48;
    if (*(s32 *)(motion + 0x0C) >= gMainWorkspace.y + 0x200000) {
        pickRandomBounceVelocity(actor, (s32 *)(motion + 0x54), (s32 *)(motion + 0x58));
        {
            s32 facing = getSpriteFacingSign(sprite);
            s32 angle = 0xE000;
            if (facing < 0)
                angle = 0xA000;
            *(s32 *)(poseAttrs + 0x20) = angle;
        }
        *(u8 *)(actor + (*(s16 *)(actor + 0x22) * 2) + 0x17) = 0;
        {
            s32 *stepCallback = (s32 *)0x08671BD8;
            sub_080C31E8(actor + 0x18, actor + 0x22, 1, *stepCallback);
        }
    }
}
