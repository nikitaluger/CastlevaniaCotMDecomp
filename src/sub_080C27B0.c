extern void unpackFloatBits(void *, void *);
extern void addFloatParts(void *, void *, void *);
extern void packFloatBits(void);

/* Add two floats: unpack both operands into 16-byte parts, add the parts, then
 * pack the result (the add routine leaves the result pointer in r0). */
void sub_080C27B0(s32 floatA, s32 floatB) {
    u8 partsA[0x10], partsB[0x10], result[0x10];
    s32 a = floatA, b = floatB;
    unpackFloatBits(&a, partsA);
    unpackFloatBits(&b, partsB);
    addFloatParts(partsA, partsB, result);
    packFloatBits();
}
