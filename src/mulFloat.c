typedef int HItype __attribute__((mode(HI)));
typedef int SItype __attribute__((mode(SI)));
typedef int DItype __attribute__((mode(DI)));
typedef unsigned int UHItype __attribute__((mode(HI)));
typedef unsigned int USItype __attribute__((mode(SI)));
typedef unsigned int UDItype __attribute__((mode(DI)));
typedef float SFtype __attribute__((mode(SF)));
typedef float DFtype __attribute__((mode(DF)));

#define FLOAT_BIT_ORDER_MISMATCH

#define EXPBITS 8
#define EXPBIAS 127
#define EXPMAX 0xff
#define FRACBITS 23
#define FRAC_NBITS 32
#define NGARDS 7L
#define GARDROUND 0x3f
#define GARDMASK 0x7f
#define GARDMSB 0x40
#define IMPLICIT_1 (1LL << (FRACBITS + NGARDS))
#define IMPLICIT_2 (1LL << (FRACBITS + 1 + NGARDS))
#define QUIET_NAN 0x100000L
#define NORMAL_EXPMIN (-(EXPBIAS)+1)
#define FRACHIGH 0x80000000L
#define FRACHIGH2 0xc0000000L

typedef enum {
    CLASS_SNAN,
    CLASS_QNAN,
    CLASS_ZERO,
    CLASS_NUMBER,
    CLASS_INFINITY
} fp_class_type;

typedef USItype fractype;
typedef UHItype halffractype;
typedef SFtype FLO_type;
typedef SItype intfrac;

typedef union {
    FLO_type value;
    fractype value_raw;
    struct {
        fractype fraction:FRACBITS __attribute__((packed));
        unsigned int exp:EXPBITS __attribute__((packed));
        unsigned int sign:1 __attribute__((packed));
    } bits;
} FLO_union_type;

typedef struct {
    fp_class_type class;
    unsigned int sign;
    int normal_exp;
    union {
        fractype ll;
        halffractype l[2];
    } fraction;
} fp_number_type;

extern void unpackFloatBits(FLO_union_type *src, fp_number_type *dst);
extern FLO_type packFloatBits(fp_number_type *src);

static inline fp_number_type *nan(void)
{
    return (fp_number_type *)0x02021E68;
}

static inline int isnan(fp_number_type *x)
{
    return x->class == CLASS_SNAN || x->class == CLASS_QNAN;
}

static inline int isinf(fp_number_type *x)
{
    return x->class == CLASS_INFINITY;
}

static inline int iszero(fp_number_type *x)
{
    return x->class == CLASS_ZERO;
}

static __inline__ fp_number_type *
_fpmul_parts(fp_number_type *a, fp_number_type *b, fp_number_type *tmp)
{
    fractype low = 0;
    fractype high = 0;

    if (isnan(a)) {
        a->sign = a->sign != b->sign;
        return a;
    }
    if (isnan(b)) {
        b->sign = a->sign != b->sign;
        return b;
    }
    if (isinf(a)) {
        if (iszero(b))
            return nan();
        a->sign = a->sign != b->sign;
        return a;
    }
    if (isinf(b)) {
        if (iszero(a)) {
            return nan();
        }
        b->sign = a->sign != b->sign;
        return b;
    }
    if (iszero(a)) {
        a->sign = a->sign != b->sign;
        return a;
    }
    if (iszero(b)) {
        b->sign = a->sign != b->sign;
        return b;
    }

    {
        DItype answer = (DItype)(a->fraction.ll) * (DItype)(b->fraction.ll);

        high = answer >> 32;
        low = answer;
    }

    tmp->normal_exp = a->normal_exp + b->normal_exp;
    tmp->sign = a->sign != b->sign;
    tmp->normal_exp += 2;
    while (high >= IMPLICIT_2) {
        tmp->normal_exp++;
        if (high & 1) {
            low >>= 1;
            low |= FRACHIGH;
        }
        high >>= 1;
    }
    while (high < IMPLICIT_1) {
        tmp->normal_exp--;

        high <<= 1;
        if (low & FRACHIGH)
            high |= 1;
        low <<= 1;
    }
    if ((high & GARDMASK) == GARDMSB) {
        if (high & (1 << NGARDS)) {
            high += GARDROUND + 1;
        } else if (low) {
            high += GARDROUND + 1;
        }
    }
    tmp->fraction.ll = high;
    tmp->class = CLASS_NUMBER;
    return tmp;
}

/**
 * Multiplies two single-precision floats in software: unpacks both operands into
 * sign/exponent/mantissa parts, multiplies and normalizes the mantissas, then repacks the result. The
 * GBA has no FPU, so this backs ordinary float multiplication.
 */
FLO_type
mulFloat(FLO_type left, FLO_type right)
{
    fp_number_type a;
    fp_number_type b;
    fp_number_type tmp;
    fp_number_type *productPtr;

    unpackFloatBits((FLO_union_type *)&left, &a);
    unpackFloatBits((FLO_union_type *)&right, &b);

    productPtr = _fpmul_parts(&a, &b, &tmp);

    return packFloatBits(productPtr);
}
