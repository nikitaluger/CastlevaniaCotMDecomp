extern void unpackFloatBits(void *src, void *dst);
extern s32 compareDecodedFloats(void *a, void *b);

struct DecodedFloat { u32 type; u32 sign; u32 exponent; u32 mantissa; };

/* Compare two floats given as bit patterns: decode both, report 1 if either is
 * NaN, and otherwise defer to the decoded-float comparator. */
s32 sub_080C2C8C(s32 aBits, s32 bBits)
{
    struct DecodedFloat decodedA;
    struct DecodedFloat decodedB;
    volatile s32 aBitsMem = aBits, bBitsMem = bBits;
    s32 aIsNaN, bIsNaN;

    unpackFloatBits(&aBitsMem, &decodedA);
    unpackFloatBits(&bBitsMem, &decodedB);

    aIsNaN = 0;
    if (decodedA.type <= 1) aIsNaN = 1;
    if (aIsNaN != 0) return 1;
    bIsNaN = 0;
    if (decodedB.type <= 1) bIsNaN = 1;
    if (bIsNaN == 0) return compareDecodedFloats(&decodedA, &decodedB);
    return 1;
}
