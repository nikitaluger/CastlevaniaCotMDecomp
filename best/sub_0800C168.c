
struct Parent { u8 _0[0x4C]; s8 f4C; };
struct Sub { u8 _0[0x14]; s32 f14; s32 f18; u8 _1C[0x08]; s32 f24; u8 _28[0x02]; u8 f2A; };
struct Obj { u8 _0[0x28]; struct Parent *f28; u8 _2C[0x0C]; struct Sub *f38; u8 _3C[0x04]; s8 f40; u8 _41[0x03]; s8 f44; };
struct Tab { s32 a; s32 b; };
extern u8 D_0863E7DC[];
extern struct Tab D_080CAB68[];
extern u16 D_03000830[];

void sub_0800C168(struct Obj *obj)
{
    struct Sub *other = obj->f38;
    struct Obj *o = obj;
    if (o->f28->f4C != 0 || o->f40 == 0) {
        other->f2A &= 0xBF;
    } else {
        other->f2A |= 0x40;
        D_03000830[2] = 0x3F50;
        D_03000830[3] = 0x0808;
    }
    other->f24 = (s32)D_0863E7DC;
    other->f14 = D_080CAB68[o->f44].a;
    other->f18 = D_080CAB68[o->f44].b;
    return;
}
