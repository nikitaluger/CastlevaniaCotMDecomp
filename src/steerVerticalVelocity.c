/* Drives a body's vertical velocity (+0x14) toward the player's Y (gMainWorkspace+0x1750):
 * pick -0x8000 / 0 / +0x28000 from a 3-entry table outside a +/-0x40000 dead zone,
 * then cancel the velocity at the level's lower/upper Y bounds. */
struct FollowVelocityTable { s32 speed[3]; };
extern struct FollowVelocityTable gFollowVerticalSpeed;
struct GlobalState { u8 _0x000[0x1750]; u32 playerY; };
extern struct GlobalState gMainWorkspace;
/**
 * Steer a following body's vertical velocity toward the player's Y: pick -0x28000, 0 or +0x28000 from
 * a three-entry speed table depending on whether the player is below, inside or above a +/-0x40000
 * dead zone around the body, then cancel the velocity at the level's lower and upper Y bounds.
 */
void steerVerticalVelocity(void *owner)
{
    u8 *body = owner;
    struct FollowVelocityTable velTable = gFollowVerticalSpeed;
    s32 speedIndex;
    s32 speed;
    if ((s32)gMainWorkspace.playerY < (s32)(*(s32 *)(body + 0x0C) + 0xFFFC0000)) speedIndex = 0;
    else if ((s32)gMainWorkspace.playerY > (s32)(*(s32 *)(body + 0x0C) + 0x40000)) speedIndex = 2;
    else speedIndex = 1;
    speed = velTable.speed[speedIndex];
    *(s32 *)(body + 0x14) = speed;
    if (*(s32 *)(body + 0x0C) > 0x019D8000 && *(s32 *)(body + 0x14) > 0)
        *(s32 *)(body + 0x14) = 0;
    else if (*(s32 *)(body + 0x0C) <= 0x01027FFF && *(s32 *)(body + 0x14) < 0)
        *(s32 *)(body + 0x14) = 0;
}
