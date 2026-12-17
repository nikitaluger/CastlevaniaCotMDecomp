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

extern FLO_type packFloatBits(fp_number_type *src);

FLO_type
sub_080C2D1C(SItype arg_a)
{
    fp_number_type in;

    in.class = CLASS_NUMBER;
    in.sign = arg_a < 0;
    if (!arg_a) {
        in.class = CLASS_ZERO;
    } else {
        in.normal_exp = FRACBITS + NGARDS;
        if (in.sign) {
            if (arg_a == (SItype)0x80000000)
                return -2147483648.0;
            in.fraction.ll = (-arg_a);
        } else
            in.fraction.ll = arg_a;

        while (in.fraction.ll < (1LL << (FRACBITS + NGARDS))) {
            in.fraction.ll <<= 1;
            in.normal_exp -= 1;
        }
    }
    return packFloatBits(&in);
}
