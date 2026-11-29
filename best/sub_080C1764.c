typedef union { u64 bits; struct { u32 lo; u32 hi; } part; } FloatMantissa;
typedef struct { s32 type; u32 sign; u32 exp; FloatMantissa mantissa; } SoftFloatWork;

u64 sub_080C1764(const SoftFloatWork *work)
{
    u32 r4 = work->mantissa.part.lo;
    u32 r5 = work->mantissa.part.hi;
    u32 r7 = work->sign;
    u32 r6 = 0;
    u32 r2 = 0;
    s32 r0 = work->type;
    u32 r1;
    u32 r3;

    if (r0 > 1)
    {
        goto loc_80C179C;
    }

    // Type 0 or 1: special values (inf/NaN)
    r6 = 0x7FF;
    r2 = 0;
    r3 = 0x80000;
    r0 = r4;
    r1 = r5;
    r1 |= r3;
    goto loc_80C1854;

loc_80C179C:
    if (r0 == 4)
    {
        goto loc_80C17F0;
    }
    if (r0 == 2)
    {
        r4 = 0;
        r5 = 0;
        goto loc_80C1858;
    }
    r0 = r5 | r4;
    if (r0 == 0)
    {
        goto loc_80C1858;
    }
    r0 = work->exp;
    if ((s32)r0 >= -1022)
    {
        goto loc_80C17E6;
    }

    // Denormal path: exp < -1022
    r2 = -1022 - (s32)r0;  // shift amount
    if (r2 > 56)
    {
        r4 = 0;
        r5 = 0;
        goto loc_80C184A;
    }

    // Shift mantissa right by (8 + shift)
    r1 = r5;
    r0 = r4;
    // 64-bit shift right by (8 + r2)
    {
        u64 mantissa = ((u64)r1 << 32) | r0;
        mantissa >>= (8 + r2);
        r5 = (u32)(mantissa >> 32);
        r4 = (u32)mantissa;
    }
    r6 = 0;
    r2 = 0;
    goto loc_80C184A;

loc_80C17E6:
    r0 = work->exp;
    if ((s32)r0 <= 1023)
    {
        goto loc_80C17FC;
    }

    // Overflow: exp > 1023 -> infinity
    r4 = 0;
    r5 = 0;
    r6 = 0x7FF;
    r2 = 0;
    goto loc_80C1852;

loc_80C17FC:
    // Normal path: -1022 <= exp <= 1023
    r6 = (s32)work->exp + 1023;  // IEEE exponent
    r1 = r5;
    r0 = r4;
    // Shift mantissa right by 8
    {
        u64 mantissa = ((u64)r1 << 32) | r0;
        mantissa >>= 8;
        r5 = (u32)(mantissa >> 32);
        r4 = (u32)mantissa;
    }
    r5 &= 0xFFFFF;
    r2 = 0;
    goto loc_80C1852;

loc_80C17F0:
    // Type 4: zero
    r4 = 0;
    r5 = 0;
    r6 = 0;
    r2 = 0;

loc_80C184A:
    // Fallthrough to pack_tail
    ;
loc_80C1852:
    // Fallthrough to pack_tail
    ;
loc_80C1854:
    // Pack tail for type 0/1
    ;
loc_80C1858:
    // pack_tail: final normalization and packing
    // Check if bit 21 of r5 is set (bit 53 of full 64-bit mantissa)
    if (r5 & 0x200000)
    {
        r5 >>= 1;
        r5 |= (r4 & 1) << 31;
        r4 >>= 1;
        r6 += 1;
    }
    // Rounding would go here but omitted for now

    r1 = r5 & 0xFFFFF;
    r1 |= r6 << 20;
    r0 = r4;
    r7 <<= 31;
    r1 |= r7;
    return ((u64)r1 << 32) | r0;
}
