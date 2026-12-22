
struct Parent { u8 _0[0x4C]; s8 f4C; };
struct Sub { u8 _0[0x14]; s32 f14; s32 f18; u8 _1C[0x08]; s32 f24; u8 _28[0x02]; u8 f2A; };
struct Obj { u8 _0[0x28]; struct Parent *f28; u8 _2C[0x0C]; struct Sub *f38; u8 _3C[0x04]; s8 f40; u8 _41[0x03]; s8 f44; };
struct Tab { s32 a; s32 b; };
extern u8 gSubGfxData[];
extern struct Tab sAnimTable[];
extern u16 D_03000830[];

/**
 * Configures the sub-object obj->f38: clears or sets its 0x40 flag depending on the parent state,
 * initializes the crossfade gfx state when the effect starts, then stores the gfx data pointer and the
 * current animation table entry's a/b values.
 */
void setupSubObject(struct Obj *obj)
{
    struct Obj *me = obj;
    struct Sub *sub = obj->f38;
    if (me->f28->f4C != 0 || me->f40 == 0) {
        sub->f2A &= 0xBF;
    } else {
        sub->f2A |= 0x40;
        D_03000830[2] = 0x3F50;
        D_03000830[3] = 0x0808;
    }
    sub->f24 = (s32)gSubGfxData;
    sub->f14 = sAnimTable[me->f44].a;
    sub->f18 = sAnimTable[me->f44].b;
    return;
}
