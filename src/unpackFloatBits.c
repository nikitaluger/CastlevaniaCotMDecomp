typedef struct {
    u32 cls;
    u32 sign;
    u32 exp;
    u32 man;
} FloatParts;

/**
 * Unpacks an IEEE-754 single-precision value into the soft-float work record: sign, exponent and
 * mantissa, classifying it as zero, number, infinity or NaN and normalising subnormal mantissas.
 */
void unpackFloatBits(u32 *bitsPtr, FloatParts *parts)
{
    u32 bits;
    u32 exp;
    u32 man;
    u32 unbiasedExp;
    u32 normExp;
    u32 nanClass;

    bits = *bitsPtr;
    man = (bits << 9) >> 9;
    exp = (bits << 1) >> 24;
    parts->sign = bits >> 31;

    if (exp == 0) {
        if (man == 0) {
            parts->cls = 2;
            return;
        }
        unbiasedExp = exp - 126;
        parts->exp = unbiasedExp;
        man <<= 7;
        parts->cls = 3;
        if (man <= 0x3FFFFFFFu) {
            normExp = unbiasedExp;
            do {
                man <<= 1;
                normExp--;
            } while (man <= 0x3FFFFFFFu);
            parts->exp = normExp;
        }
        parts->man = man;
        return;
    }

    if (exp == 0xFF) {
        if (man == 0) {
            parts->cls = 4;
            return;
        }
        nanClass = man & 0x100000u;
        if (nanClass != 0) {
            nanClass = 1;
        }
        parts->cls = nanClass;
        parts->man = man;
        return;
    }

    parts->exp = exp - 127;
    parts->cls = 3;
    parts->man = (man << 7) | 0x40000000u;
}
