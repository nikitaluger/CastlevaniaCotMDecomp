/**
 * Runs the camera's per-frame timer. The first frame marks the camera busy; while the 60-frame timer
 * counts down it reports busy. When the timer expires it advances the frame counter, clears the busy
 * flag, and--if a latch is requested--copies the camera target into the current value and clears the
 * latched flag. Returns 2 while busy, 0 when idle.
 */
s32 camera_update(void) {
    u8 *camera = (u8 *)0x02021E90;
    u8 flags;
    u16 *cameraTimer;
    u8 *cameraFlags;
    u32 timerValue;

    cameraFlags = camera + 0x145C;
    flags = *cameraFlags;
    {
        u32 activeBit = 1;
        if ((flags & activeBit) == 0) {
            *cameraFlags = flags | activeBit;
            return 2;
        }
    }

    cameraTimer = (u16 *)(camera + 0x145A);
    if (*cameraTimer == 0) {
        *cameraTimer = 0x3C;
    }
    timerValue = *cameraTimer;
    timerValue = timerValue - 1;
    *cameraTimer = timerValue;
    if ((u16)timerValue != 0) {
        return 2;
    }

    *(s32 *)(camera + 0x1454) += 1;

    { u8 newFlags; newFlags = *cameraFlags; flags = 0xFE; flags &= newFlags; }
    *cameraFlags = flags;
    if (flags & 2) {
        u8 latchValue;
        *cameraFlags = flags & 0xFD;
        latchValue = *(camera + 0x1444);
        *(camera + 0x143C) = latchValue;
    }

    return 0;
}
