typedef struct {
    u32 f0;
    u32 flags;
} Scene;

extern void _call_via_r1(void *obj, int f);

typedef struct Rec_sub_080AEDE8_o {
    u8 pad0[0x24];
    int m24;
    u8 pad28[0x10];
    void * m38;
    u8 pad3C[0x30];
    u32 m6C;
    u8 pad70[0xC];
    u32 m7C;
    u8 pad80[0xC];
    u8 m8C;
} Rec_sub_080AEDE8_o;
typedef struct Rec_sub_080AEDE8_s {
    u8 pad0[0x2A];
    u8 m2A;
} Rec_sub_080AEDE8_s;
void sub_080AEDE8(Rec_sub_080AEDE8_o *o)
{
    Rec_sub_080AEDE8_s *s;
    u32 v;

    s = o->m38;
    o->m7C += 192 << 2;
    o->m6C += 0xFEFF0000;
    if ((((Scene *)0x02021E90)->flags & 1) == (o->m8C & 1)) {
        s->m2A |= 0x40;
    } else {
        s->m2A &= 0xBF;
    }
    v = o->m6C;
    if ((int)v <= (128 << 9)) {
        o->m6C = 128 << 9;
        _call_via_r1(o, o->m24);
    }
}
