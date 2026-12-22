/* Compare two IEEE-754 single-precision floats given as raw bit patterns.
 * Each pattern is decoded by unpackFloatBits into {type, sign, exponent, mantissa};
 * if either operand is a NaN (decoded type <= 1) the comparison reports
 * unordered (1), otherwise compareDecodedFloats orders the two decoded values. */
extern void unpackFloatBits(void *src, void *dst);
extern s32 compareDecodedFloats(void *a, void *b);

s32 sub_080C2BB4(s32 bitsA, s32 bitsB)
{
    u32 decodedA[4]; /* type, sign, exponent, mantissa */
    u32 decodedB[4]; /* type, sign, exponent, mantissa */
    volatile s32 rawA = bitsA, rawB = bitsB;
    s32 isNanA, isNanB;

    unpackFloatBits(&rawA, decodedA);
    unpackFloatBits(&rawB, decodedB);

    isNanA = 0;
    if (decodedA[0] <= 1) isNanA = 1;
    if (isNanA != 0) return 1;
    isNanB = 0;
    if (decodedB[0] <= 1) isNanB = 1;
    if (isNanB == 0) return compareDecodedFloats(decodedA, decodedB);
    return 1;
}
