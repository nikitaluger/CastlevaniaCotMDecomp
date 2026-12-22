struct SSteer { u8 _0[0x10]; u16 f10; };
extern s32 setAnimationFrame(s32, s32, s32, s32);
extern s32 isPointWithinRange(s32, s32, s32, s32, s32);
extern s32 getSpriteFacingSign(s32);
extern s32 randomSignedOffset(s32);
extern void randomizeLaunchOffsets(void *, void *);
extern void sub_08014B1C(s32, s32, s32, s32);
extern void setSpriteFlip(s32, s32);
extern void invokeScriptStep(void *, void *, s32);

/**
 * Per-frame chase steering for an entity: if the target lies within its motion box, it counts down the
 * steer wait timer and either jitters the launch offsets or, when the timer runs out, reverses the
 * steer direction, clears the script flag and advances the entity's script; otherwise it steers the
 * motion toward the target and updates the sprite flip.
 */
void updateEntitySteerChase(void *self)
{
    u8 *entity = (u8 *)self;
    u8 *sprite = *(u8 **)(entity + 0x38);
    u8 *motion = *(u8 **)(entity + 0x3c);
    u8 *animState = motion + 0x34;
    u8 *steer = motion + 0x48;
    s32 targetX;
    s32 targetY;
    u32 workspace;
    u32 workspaceOffset;

    do { setAnimationFrame((s32)sprite, (s32)animState, 0, 1); } while (0);
    workspace = 0x02025FF0;
    workspaceOffset = 0x1728;
    targetX = *(s32 *)(workspace + workspaceOffset) + *(s32 *)(steer + 8);
    workspaceOffset = 0x172C;
    targetY = *(s32 *)(workspace + workspaceOffset) + *(s32 *)(steer + 0x0C);

    do { if (isPointWithinRange((s32)motion, targetX, targetY, 0x100000, 0x100000) == 1)
    {
        s32 waitTimer = *(u16 *)(steer + 0x12) - 1;
        *(u16 *)(steer + 0x12) = waitTimer;
        if ((waitTimer << 16) >= 0)
        {
            do { do { randomizeLaunchOffsets(motion + 0x50, motion + 0x54); } while (0); } while (0);
        }
        else
        {
            if (getSpriteFacingSign((s32)sprite) > 0)
                *(s32 *)(steer + 8) = -0x300000;
            else
                *(s32 *)(steer + 8) = 0x300000;
            *(s32 *)(steer + 0x0C) = randomSignedOffset(0x200000) - 0x300000;
            ((struct SSteer *)steer)->f10 = 0;
            {
                s16 scriptIndex = *(s16 *)(entity + 0x22);
                *(u8 *)(entity + scriptIndex * 2 + 0x19) = 0;
                {
                    s32 *callbacks = (s32 *)0x08671BB0;
                    do { invokeScriptStep(entity + 0x18, entity + 0x22, *callbacks); } while (0);
                }
            }
            return;
        }
    } } while (0);
    sub_08014B1C((s32)motion, (s32)(steer + 0x18), targetX, targetY);
    do { do { do { setSpriteFlip((s32)sprite, *(s32 *)(steer + 0x1C)); } while (0); } while (0); } while (0);
}
