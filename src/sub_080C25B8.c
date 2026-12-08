typedef struct {
    u32 cls;
    u32 sign;
    u32 exp;
    u32 man;
} FloatParts;

void sub_080C25B8(u32 *src, FloatParts *out)
{
    u32 v;
    u32 exp;
    u32 man;
    u32 e;
    u32 c;
    u32 t;

    v = *src;
    man = (v << 9) >> 9;
    exp = (v << 1) >> 24;
    out->sign = v >> 31;

    if (exp == 0) {
        if (man == 0) {
            out->cls = 2;
            return;
        }
        e = exp - 126;
        out->exp = e;
        man <<= 7;
        out->cls = 3;
        if (man <= 0x3FFFFFFFu) {
            c = e;
            do {
                man <<= 1;
                c--;
            } while (man <= 0x3FFFFFFFu);
            out->exp = c;
        }
        out->man = man;
        return;
    }

    if (exp == 0xFF) {
        if (man == 0) {
            out->cls = 4;
            return;
        }
        t = man & 0x100000u;
        if (t != 0) {
            t = 1;
        }
        out->cls = t;
        out->man = man;
        return;
    }

    out->exp = exp - 127;
    out->cls = 3;
    out->man = (man << 7) | 0x40000000u;
}
