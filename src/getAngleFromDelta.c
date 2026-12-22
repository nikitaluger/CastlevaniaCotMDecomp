extern u16 atanTable[];
s32 divideUnsigned(s32 num, s32 denom);

/**
 * Computes the direction of a 2D vector (deltaX, deltaY) as a 16-bit angle
 * (0x10000 is a full turn, 0x4000 is 90 degrees), using the arctan table for
 * the ratio and the vector's signs to pick the quadrant. Returns 0 for the
 * zero vector.
 */
s32 getAngleFromDelta(s32 deltaY, s32 deltaX)
{
    s32 absX;
    s32 absY;
    s32 angle;

    if (deltaX == 0 && deltaY == 0)
        return 0;

    absX = deltaX;
    if (absX < 0)
        absX = -absX;
    absY = deltaY;
    if (absY < 0)
        absY = -absY;

    /* Normalise so the ratio fits the table's 9-bit index (512 entries). */
    if ((u32)absX < (u32)absY) {
        while (absX & 0xFF800000) {
            absX = (u32)absX >> 1;
            absY = (u32)absY >> 1;
        }
        if (absY == 0) {
            return ((deltaX >> 31) & 0x8000);
        } else {
            angle = atanTable[divideUnsigned(absX << 9, absY)];
            angle = 0x4000 - angle;
        }
    } else {
        while (absY & 0xFF800000) {
            absX = (u32)absX >> 1;
            absY = (u32)absY >> 1;
        }
        if (absX == 0) {
            s32 quarterTurn = 0x4000;
            if (deltaY < 0)
                quarterTurn = 0xC000;
            return quarterTurn;
        } else {
            angle = atanTable[divideUnsigned(absY << 9, absX)];
        }
    }

    /* Fold the first-quadrant angle into the quadrant given by the signs. */
    if (deltaY < 0) {
        if (deltaX < 0)
            return angle + 0x8000;
        else
            return 0x10000 - angle;
    } else {
        if (deltaX < 0)
            return 0x8000 - angle;
        else
            return angle;
    }
}
