s32 scaleByRandom(s32);
s32 randomSignedOffset(s32);
s16 remainderU8(s32, s32);

/* Picks a new horizontal direction (0/1/2) stored in the pose block, then
 * returns a randomly scattered horizontal velocity and a rising vertical
 * velocity for that direction. */
/**
 * Picks a new horizontal bounce direction (0, 1 or 2) for the actor's pose block, then writes a
 * randomly scattered horizontal velocity and a rising vertical velocity matching that direction.
 */
void pickRandomBounceVelocity(u8 *actor, s32 *outX, s32 *outY) {
    u8 *poseBlock;
    s32 randRange, scatter, lift;

    poseBlock = *(u8 **)(actor + 0x3C) + 0x48;
    *(s16 *)(poseBlock + 6) = remainderU8(scaleByRandom(2) + *(s16 *)(poseBlock + 6) + 1, 3);
    randRange = 0x10000;
    scatter = randomSignedOffset(randRange) * 0x10;
    lift = randomSignedOffset(randRange) * 0x10 + 0xFFA80000;
    switch (*(s16 *)(poseBlock + 6)) {
    case 0:
        *outX = scatter;
        break;
    case 1:
        *outX = -(scatter + 0x680000);
        break;
    case 2:
        *outX = scatter + 0x680000;
        break;
    }
    *outY = lift;
}
