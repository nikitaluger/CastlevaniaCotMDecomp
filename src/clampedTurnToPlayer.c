extern s32 getAngleFromDelta(s32, s32);
extern s32 getAngleTurnDirection(s32, s32);
extern s32 angleWithinRange(s32, s32, s32);

struct PlayerPosition { u8 _0[0x174C]; s32 playerX; s32 playerY; };
extern struct PlayerPosition gMainWorkspace;

/* Computes a heading toward the player, expressed relative to the work state's
 * facing direction and clamped to within plus or minus 0x1800. */
/**
 * Computes the angle from work's current facing toward the player, measured from the actor's offset
 * position, and returns the turn amount to apply this frame. When the player direction lies within
 * +/-0x1800 of work's facing it returns the exact difference; otherwise it returns the maximum step
 * (+/-0x1800) in the turn direction. Used by the homing motion update to steer velocity toward the
 * player.
 */
s32 clampedTurnToPlayer(void *actor, void *work) {
    s32 angleToPlayer;
    s32 facing;
    s32 moveX;
    s32 moveY;
    angleToPlayer = getAngleFromDelta(gMainWorkspace.playerY - (*(s32 *)((u8 *)work + 0x94) + *(s32 *)((u8 *)actor + 0x6C)),
                      gMainWorkspace.playerX - (*(s32 *)((u8 *)work + 0x90) + *(s32 *)((u8 *)actor + 0x5C)));
    moveX = *(s32 *)((u8 *)work + 0x90) - *(s32 *)((u8 *)work + 0x7C);
    moveY = *(s32 *)((u8 *)work + 0x94) - *(s32 *)((u8 *)work + 0x80);
    facing = getAngleFromDelta(moveY, moveX) & 0xFFFF;
    if (angleWithinRange(facing, 0xC0 << 5, angleToPlayer) != 0) {
        return angleToPlayer - facing;
    }
    if (getAngleTurnDirection(facing, angleToPlayer) == 1) {
        return 0xC0 << 5;
    }
    return 0xFFFFE800;
}
