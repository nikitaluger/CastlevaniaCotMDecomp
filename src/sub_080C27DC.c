extern void unpackFloatBits(s32*,void*);
extern void *addFloatParts(void*,void*,void*);
extern s32 packFloatBits(void*);

/* Software floating-point subtraction: unpack both binary32 bit patterns into
 * their four-word parts, flip the right operand's sign, add and repack. */
s32 sub_080C27DC(s32 lhs, s32 rhs) {
    s32 a, b;
    u32 lhsParts[4], rhsParts[4], sumParts[4];
    a = lhs; b = rhs;
    unpackFloatBits(&a, lhsParts);
    unpackFloatBits(&b, rhsParts);
    rhsParts[1] ^= 1;
    return packFloatBits(addFloatParts(lhsParts, rhsParts, sumParts));
}
