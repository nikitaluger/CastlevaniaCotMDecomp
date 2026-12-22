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
#define LSHIFT(a) { a = (a & 1) | (a >> 1); }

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

extern unsigned long long negateInt64(unsigned long long);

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

/**
 * Adds two double-precision floats given as decomposed sign/exponent/fraction parts: it aligns the
 * exponents, adds or subtracts the fractions and renormalises the sum. Returns the result, or a
 * NaN/inf operand when one is passed.
 */
fp_number_type *
addDoubleParts(fp_number_type *a, fp_number_type *b, fp_number_type *result)
{
    intfrac diff_fraction;

    int a_normal_exp;
    int b_normal_exp;
    fractype a_fraction;
    fractype b_fraction;

    if (isnan(a)) {
        return a;
    }
    if (isnan(b)) {
        return b;
    }
    if (isinf(a)) {
        if (isinf(b) && a->sign != b->sign)
            return nan();
        return a;
    }
    if (isinf(b)) {
        return b;
    }
    if (iszero(b)) {
        if (iszero(a)) {
            *result = *a;
            result->sign = a->sign & b->sign;
            return result;
        }
        return a;
    }
    if (iszero(a)) {
        return b;
    }

    {
        int diff;

        a_normal_exp = a->normal_exp;
        b_normal_exp = b->normal_exp;
        a_fraction = a->fraction.ll;
        b_fraction = b->fraction.ll;

        diff = a_normal_exp - b_normal_exp;

        if (diff < 0)
            diff = -diff;
        if (diff < FRAC_NBITS) {
            while (a_normal_exp > b_normal_exp) {
                b_normal_exp++;
                LSHIFT(b_fraction);
            }
            while (b_normal_exp > a_normal_exp) {
                a_normal_exp++;
                LSHIFT(a_fraction);
            }
        } else {
            if (a_normal_exp > b_normal_exp) {
                b_normal_exp = a_normal_exp;
                b_fraction = 0;
            } else {
                a_normal_exp = b_normal_exp;
                a_fraction = 0;
            }
        }
    }

    if (a->sign != b->sign) {
        if (a->sign) {
            diff_fraction = negateInt64(a_fraction) + b_fraction;
        } else {
            diff_fraction = a_fraction - b_fraction;
        }
        if (diff_fraction >= 0) {
            result->sign = 0;
            result->normal_exp = a_normal_exp;
            result->fraction.ll = diff_fraction;
        } else {
            result->sign = 1;
            result->normal_exp = a_normal_exp;
            result->fraction.ll = negateInt64((unsigned long long)diff_fraction);
        }
        while (result->fraction.ll < IMPLICIT_1 && result->fraction.ll) {
            result->fraction.ll <<= 1;
            result->normal_exp--;
        }
    } else {
        result->sign = a->sign;
        result->normal_exp = a_normal_exp;
        result->fraction.ll = a_fraction + b_fraction;
    }
    result->class = CLASS_NUMBER;

    if (result->fraction.ll >= IMPLICIT_2) {
        LSHIFT(result->fraction.ll);
        result->normal_exp++;
    }
    return result;
}
