typedef int HItype __attribute__((mode(HI)));
typedef int SItype __attribute__((mode(SI)));
typedef int DItype __attribute__((mode(DI)));
typedef unsigned int UHItype __attribute__((mode(HI)));
typedef unsigned int USItype __attribute__((mode(SI)));
typedef unsigned int UDItype __attribute__((mode(DI)));
typedef float SFtype __attribute__((mode(SF)));
typedef float DFtype __attribute__((mode(DF)));

#define FLOAT_WORD_ORDER_MISMATCH
#define FLOAT_BIT_ORDER_MISMATCH

#define EXPBITS 11
#define EXPBIAS 1023
#define EXPMAX 0x7ff
#define FRACBITS 52
#define FRAC_NBITS 64
#define NGARDS 8L
#define GARDROUND 0x7f
#define GARDMASK 0xff
#define GARDMSB 0x80
#define IMPLICIT_1 (1LL << (FRACBITS + NGARDS))
#define IMPLICIT_2 (1LL << (FRACBITS + 1 + NGARDS))
#define QUIET_NAN 0x8000000000000LL
#define NORMAL_EXPMIN (-(EXPBIAS)+1)
#define FRACHIGH 0x8000000000000000LL
#define FRACHIGH2 0xc000000000000000LL

typedef enum {
    CLASS_SNAN,
    CLASS_QNAN,
    CLASS_ZERO,
    CLASS_NUMBER,
    CLASS_INFINITY
} fp_class_type;

typedef UDItype fractype;
typedef USItype halffractype;
typedef DFtype FLO_type;
typedef DItype intfrac;

typedef union {
    FLO_type value;
    fractype value_raw;
    halffractype words[2];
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

extern void unpackDouble(FLO_union_type *src, fp_number_type *dst);
extern FLO_type packDouble(fp_number_type *src);

static inline fp_number_type *nan(void)
{
    return (fp_number_type *)0x02021E50;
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
_fpdiv_parts(fp_number_type *a, fp_number_type *b)
{
    fractype bit;
    fractype numerator;
    fractype denominator;
    fractype quotient;

    if (isnan(a)) {
        return a;
    }
    if (isnan(b)) {
        return b;
    }

    a->sign = a->sign ^ b->sign;

    if (isinf(a) || iszero(a)) {
        if (a->class == b->class)
            return nan();
        return a;
    }

    if (isinf(b)) {
        a->fraction.ll = 0;
        a->normal_exp = 0;
        return a;
    }
    if (iszero(b)) {
        a->class = CLASS_INFINITY;
        return a;
    }

    {
        a->normal_exp = a->normal_exp - b->normal_exp;
        numerator = a->fraction.ll;
        denominator = b->fraction.ll;

        if (numerator < denominator) {
            numerator *= 2;
            a->normal_exp--;
        }
        bit = IMPLICIT_1;
        quotient = 0;
        while (bit) {
            if (numerator >= denominator) {
                quotient |= bit;
                numerator -= denominator;
            }
            bit >>= 1;
            numerator *= 2;
        }

        if ((quotient & GARDMASK) == GARDMSB) {
            if (quotient & (1 << NGARDS)) {
                quotient += GARDROUND + 1;
            } else if (numerator) {
                quotient += GARDROUND + 1;
            }
        }

        a->fraction.ll = quotient;
        return (a);
    }
}

/**
 * Divides two doubles: unpacks both into sign/exponent/fraction form, runs the long-division core
 * (with guard-bit rounding), and packs the result back. Soft-float helper standing in for the hardware
 * double divide.
 */
FLO_type
divideDouble(FLO_type arg_a, FLO_type arg_b)
{
    fp_number_type a;
    fp_number_type b;
    fp_number_type *res;

    unpackDouble((FLO_union_type *)&arg_a, &a);
    unpackDouble((FLO_union_type *)&arg_b, &b);

    res = _fpdiv_parts(&a, &b);

    return packDouble(res);
}
