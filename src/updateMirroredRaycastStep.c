extern s32 randomSignedOffset(s32);
extern void setAnimationFrame(s32, void *, s32, s32);
extern s32 findFloorOffset(s32, s32, s32);
extern void spawnResultObject(s32, s32);
extern void invokeScriptStep(void *, void *, s32);
extern s32 signedRemainder(s16, s32);

/* On a periodic trigger, spawn two result objects at mirrored offsets; advance
 * the step counters and end the script step once the repeat limit is passed. */
/* Every 3 timer ticks, probe the floor at two mirrored offsets around the base position and spawn result objects on hits; after 10 repeats, clear a slot flag and end the script step via the timer callback handler. */ void updateMirroredRaycastStep(u8 *actor)
{
    s32 sprite;
    u8 *work;
    s32 *floorLimitPtr;
    u8 *animArg;
    u8 *control;
    s32 range;
    s32 floorLimit;
    s32 floorOffset;
    s32 coord;
    s32 spawnY;
    u8 *stepCounterPtr;
    s32 *timerHandlers;

    sprite = *((s32 *) (actor + 0x38));
    work = *((u8 **) (actor + 0x3C));
    animArg = work + 0x34;
    control = work + 0x48;
    setAnimationFrame(sprite, animArg, 9, 0);
    floorLimitPtr = &floorLimit;
    if ((signedRemainder(*((s16 *) (control + 0x16)), 3) << 16) == 0)
    {
        range = 0x10000;
        coord = ((*((s32 *) (work + 8))) + (((*((s16 *) (control + 0x18))) + 1) * 0x110000)) + (randomSignedOffset(range) * 3);
        floorOffset = findFloorOffset(coord, *((s32 *) (work + 0xC)), 0x11);
        floorLimit = 0x7FFFFF;
        if (floorOffset <= floorLimit)
        {
            spawnY = (*((s32 *) (work + 0xC))) + floorOffset;
            spawnResultObject(coord, spawnY);
        }
        coord = ((*((s32 *) (work + 8))) - (((*((s16 *) (control + 0x18))) + 1) * 0x110000)) + (randomSignedOffset(range) * 3);
        floorOffset = findFloorOffset(coord, *((s32 *) (work + 0xC)), 0x11);
        if (floorOffset <= (*floorLimitPtr))
        {
            spawnY = (*((s32 *) (work + 0xC))) + floorOffset;
            spawnResultObject(coord, spawnY);
        }
        *((u16 *) (control + 0x18)) = (*((u16 *) (control + 0x18))) + 1;
    }
    *((u16 *) (control + 0x16)) = (*((u16 *) (control + 0x16))) + 1;
    if ((*((s16 *) (control + 0x18))) > 9)
    {
        stepCounterPtr = (u8 *) ((((u32) (*((s16 *) (actor + 0x22)))) * 2) + ((u32) actor));
        *((u8 *) (stepCounterPtr + 0x19)) = 0;
        timerHandlers = (s32 *) 0x08671BB0;
        invokeScriptStep(actor + 0x18, actor + 0x22, *timerHandlers);
    }
}
