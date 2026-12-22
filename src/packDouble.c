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

static inline int isnan(fp_number_type *x)
{
    return x->class == CLASS_SNAN || x->class == CLASS_QNAN;
}

static inline int isinf(fp_number_type *x)
{
    return x->class == CLASS_INFINITY;
}

extern unsigned long long lshr64(unsigned long long, int);

static inline int iszero(fp_number_type *x)
{
    return x->class == CLASS_ZERO;
}

/**
 * Packs an unpacked floating-point number into its IEEE 754 double-precision bit representation,
 * handling NaN, infinity, zero, denormals, overflow, and rounding.
 */
FLO_type packDouble(fp_number_type *num)
{
    FLO_union_type dst;
    fractype fraction = num->fraction.ll;
    int sign = num->sign;
    int exp = 0;

    if (isnan(num)) {
        exp = EXPMAX;
        if (num->class == CLASS_QNAN || 1) {
            fraction |= QUIET_NAN;
        }
    } else if (isinf(num)) {
        exp = EXPMAX;
        fraction = 0;
    } else if (iszero(num)) {
        exp = 0;
        fraction = 0;
    } else if (fraction == 0) {
        exp = 0;
    } else {
        if (num->normal_exp < NORMAL_EXPMIN) {
            int shift = NORMAL_EXPMIN - num->normal_exp;
            exp = 0;
            if (shift > FRAC_NBITS - NGARDS) {
                fraction = 0;
            } else {
                fraction = lshr64(fraction, shift);
            }
            fraction >>= NGARDS;
        } else if (num->normal_exp > EXPBIAS) {
            exp = EXPMAX;
            fraction = 0;
        } else {
            exp = num->normal_exp + EXPBIAS;
            if ((fraction & GARDMASK) == GARDMSB) {
                if (fraction & (1 << NGARDS))
                    fraction += GARDROUND + 1;
            } else {
                fraction += GARDROUND;
            }
            if (fraction >= IMPLICIT_2) {
                fraction >>= 1;
                exp += 1;
            }
            fraction >>= NGARDS;
        }
    }

    dst.bits.fraction = fraction;
    dst.bits.exp = exp;
    dst.bits.sign = sign;

    {
        halffractype tmp = dst.words[0];
        dst.words[0] = dst.words[1];
        dst.words[1] = tmp;
    }

    return dst.value;
}
