void sub_080C36E0(void);
#define ROR(x, n) (((x) >> (n)) | ((x) << (32 - (n))))
u32 sub_080C389C(u32 a, u32 b)
{
    u32 scale;
    u32 bits;
    u32 saved;
    u32 t;
    if (b != 0) {
        scale = 1;
        if (a < b) {
            return a;
        }
        t = 0x10000000U;
    loop1:
        if (b >= t) {
            goto loop2;
        }
        if (b >= a) {
            goto loop2;
        }
        b <<= 4;
        scale <<= 4;
        goto loop1;
    loop2:
        t <<= 3;
    loop2a:
        if (b >= t) {
            goto digit;
        }
        if (b >= a) {
            goto digit;
        }
        b <<= 1;
        scale <<= 1;
        goto loop2a;
    digit:
        bits = 0;
        if (a >= b) {
            a -= b;
        }
        t = b >> 1;
        if (a >= t) {
            a -= t;
            bits |= ROR(scale, 1);
        }
        t = b >> 2;
        if (a >= t) {
            a -= t;
            bits |= ROR(scale, 2);
        }
        t = b >> 3;
        if (a >= t) {
            a -= t;
            bits |= ROR(scale, 3);
        }
        saved = scale;
        if (a == 0) {
            goto fixup;
        }
        scale >>= 4;
        if (scale == 0) {
            goto fixup;
        }
        b >>= 4;
        goto digit;
    fixup:
        bits &= 0xE0000000U;
        if (bits == 0) {
            return a;
        }
        if (bits & ROR(saved, 3)) {
            a += b >> 3;
        }
        if (bits & ROR(saved, 2)) {
            a += b >> 2;
        }
        if (bits & ROR(saved, 1)) {
            a += b >> 1;
        }
        return a;
    }
    sub_080C36E0();
    return 0;
}
