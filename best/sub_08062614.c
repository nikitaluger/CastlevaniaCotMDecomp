extern void sub_0805FDF0(s32);
extern void sub_0805FE28(s32, s32);
extern void sub_0805FE8C(s32, s32, s32);
extern void sub_0805FEB4(s32);
extern void sub_0805FEC8(u16);
extern void sub_0806271C(void);

typedef struct Rec_sub_08062614_g {
    u8 pad0[0x94];
    u8 m94;
} Rec_sub_08062614_g;
typedef struct Rec_sub_08062614_temp {
    u8 pad0[0x2];
    u16 m2;
    u8 pad4[0x10];
    void * m14;
    u8 pad18[0xA];
    s16 m22;
} Rec_sub_08062614_temp;
static inline void sub_08062614_step(Rec_sub_08062614_g *g, u8 *baseCopy, u8 *songBase_in)
{
  u8 *songBase = songBase_in;
  u32 songOff;
  u32 off;
  u32 v;
  s32 calc_1;
  s32 calc_2;
  songOff = g->m94 * 4;
  off = 0x1443;
  sub_0805FEC8(*(u16 *)(songBase + 2 + songOff));
  v = *(u8 *)(baseCopy + off);
  calc_1 = 0xF0 - (v << 3);
  calc_2 = -(calc_1 >> 1);
  off -= 0x91;
  *(s16 *)(baseCopy + off) = (s16)calc_2;
}

void sub_08062614(void *arg0)
{
    u8 sp0[0xC0];
    s16 spC0[0x40];
    s32 sp140;
    Rec_sub_08062614_temp *self;
    Rec_sub_08062614_g *g;
    u8 *base;
    u8 *baseCopy;
    u8 *p1360;
    volatile u32 *dma;
    s16 *pal;
    u32 i;
    u32 off1262;
    u32 rgb;
    s32 zero;
    u32 off13AF;
    Rec_sub_08062614_temp *temp;

    temp = (u8 *)arg0;
    self = temp;
    do { g = (u8 *)0x02025368; } while (0);
    base = (u8 *)0x02021E90;
    sp140 = (0x9B << 5); p1360 = base + sp140;
    zero = 0;
    *p1360 = (u8)zero;
    sp140 = zero;
    dma = (volatile u32 *)0x040000D4;
    dma[0] = (u32)&sp140;
    dma[1] = (u32)sp0;
    dma[2] = 0x85000050;
    (void)dma[2];
    baseCopy = base;
    pal = spC0;
    i = 0;
    do {
        *pal = (s16)(i + 0x41);
        pal++;
        i++;
    } while (i <= 0x1F);
    dma[0] = (u32)sp0;
    off1262 = 0x1262;
    rgb = (*(u16 *)(baseCopy + off1262) & (0xF8 << 5)) << 3;
    dma[1] = rgb + 0x06000500;
    dma[2] = 0x800000A0;
    (void)dma[2];
    dma[0] = 0x08442650;
    dma[1] = 0xA0 << 0x13;
    dma[2] = 0x80000010;
    (void)dma[2];
    sub_0805FDF0(dma[2]);
    sub_0805FE28(0, 0x41);
    sub_0805FE8C(0, 1, 1);
    sub_0805FEB4(0);
    sub_08062614_step(g, baseCopy, (u8 *)0x080DEA4C);
    off13AF = 0x13AF;
    *(u8 *)(baseCopy + off13AF) = 0xFF;
    self->m2 = self->m2 | (0x80 << 4);
    self->m22 = 0;
    self->m14 = (void *)sub_0806271C;
}
