struct DoubleBits {
    u32 lo;
    u32 mant : 20;
    u32 exp : 11;
    u32 sign : 1;
};

void sub_080C18AC(void *src, void *dst) {
int __repair_constant_index;
    u32 *s = (u32 *)src;
    volatile u32 *d = (volatile u32 *)dst;
    struct DoubleBits x __attribute__((aligned(8)));
    u32 lo, mant, exp, mh, ml;
    u32 temp;
    u32 temp2;
    
    x.lo = s[1];
    ((u32 *)&x)[1] = s[0];
    lo = x.lo;
    mant = x.mant;
    exp = x.exp;
    d[1] = x.sign;
    if (exp == 0) {
        if ((lo | mant) == 0) {
            d[0] = 2;
        } else {
            d[2] = -1022;
            mh = (lo >> 24) | (mant << 8);
            ml = lo << 8;
            d[0] = 3;
            if (mh <= 0x0FFFFFFF) {
                do {
                    mh = (ml >> 31) | (mh << 1);
                    ml <<= 1;
                    d[2]--;
                } while (mh <= 0x0FFFFFFF);
            }
            d[3] = ml;
            d[4] = mh;
        }
    } else if (exp == 0x7FF) {
        if ((lo | mant) == 0) {
            d[0] = 4;
        } else {
            if (mant & 0x80000) { d[0] = 1; } else { {__repair_constant_index=0;d[__repair_constant_index] = 0;} }
            d[3] = lo;
            d[4] = mant;
        }
    } else {
        d[2] = exp - 1023;
        {__repair_constant_index=0;d[__repair_constant_index] = 3;}
        do { __repair_constant_index = lo >> 24; } while (0);
        d[3] = lo << 8;
        temp2 = 0x10000000 | __repair_constant_index;
        do { d[4] = temp2 | mant << 8; } while (0);
    }
}

