extern void unpackDouble(void *src, void *dst);
extern u64 lshr64(u64 val, u32 sh);

/**
 * libgcc soft-float helper that converts an IEEE-754 double, given as its low
 * and high 32-bit words, to a signed 32-bit integer. It truncates toward zero,
 * returns 0 for NaN, zero or magnitudes below 1.0, and saturates to
 * INT_MAX/INT_MIN when the exponent is too large for an int.
 */
s32 doubleToIntSaturating(s32 lowWord, s32 highWord)
{
    u32 unpacked[7];
    s32 isZero, isNaN, isInfinite;
    s32 exponent, shift;
    s32 intValue;

    unpacked[5] = (u32)lowWord;
    unpacked[6] = (u32)highWord;
    unpackDouble(&unpacked[5], unpacked);

    isZero = 0;
    if (unpacked[0] == 2) isZero = 1;
    if (isZero) return 0;

    isNaN = 0;
    if ((u32)unpacked[0] <= 1) isNaN = 1;
    if (isNaN) return 0;

    isInfinite = 0;
    if (unpacked[0] == 4) isInfinite = 1;
    if (isInfinite) return unpacked[1] ? 0x80000000 : 0x7FFFFFFF;

    exponent = (s32)unpacked[2];
    if (exponent < 0) return 0;
    if (exponent > 30) return unpacked[1] ? 0x80000000 : 0x7FFFFFFF;

    shift = 60 - exponent;
    intValue = (s32)lshr64(*(u64 *)&unpacked[3], shift);
    if (unpacked[1]) intValue = -intValue;
    return intValue;
}
