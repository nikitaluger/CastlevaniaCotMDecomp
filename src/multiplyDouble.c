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
        {
            UDItype nl = a->fraction.ll & 0xffffffff;
            UDItype nh = a->fraction.ll >> 32;
            UDItype ml = b->fraction.ll & 0xffffffff;
            UDItype mh = b->fraction.ll >> 32;
            UDItype pp_ll = ml * nl;
            UDItype pp_hl = mh * nl;
            UDItype pp_lh = ml * nh;
            UDItype pp_hh = mh * nh;
            UDItype res2 = 0;
            UDItype res0 = 0;
            UDItype ps_hh__ = pp_hl + pp_lh;
            if (ps_hh__ < pp_hl)
                res2 += 0x100000000LL;
            pp_hl = (ps_hh__ << 32) & 0xffffffff00000000LL;
            res0 = pp_ll + pp_hl;
            if (res0 < pp_ll)
                res2++;
            res2 += ((ps_hh__ >> 32) & 0xffffffffL) + pp_hh;
            high = res2;
            low = res0;
        }
    }

    tmp->normal_exp = a->normal_exp + b->normal_exp;
    tmp->sign = a->sign != b->sign;
    tmp->normal_exp += 4;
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
 * Multiplies two doubles in software: unpacks each operand into sign, exponent and fraction,
 * multiplies the mantissas (rounding to nearest), then packs the result. Part of the game's soft-float
 * math helpers, used by updateCrossfadeEffect.
 */
FLO_type
multiplyDouble(FLO_type lhs, FLO_type rhs)
{
    fp_number_type a;
    fp_number_type b;
    fp_number_type tmp;
    fp_number_type *res;

    unpackDouble((FLO_union_type *)&lhs, &a);
    unpackDouble((FLO_union_type *)&rhs, &b);

    res = _fpmul_parts(&a, &b, &tmp);

    return packDouble(res);
}
