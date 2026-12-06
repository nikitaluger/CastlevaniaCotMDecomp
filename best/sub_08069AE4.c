extern void sub_0806C5EC(void *, void *, void *, void *);
extern void sub_0806C6B0(void *, void *, void *, void *);
extern void sub_08010320(u8);
extern void sub_080C31E4(void *, void *, s32);

void sub_08069AE4(u8 *self)
{
    u8 *source;
    u8 *work;
    u8 *sprite;
    u8 *workCopy;
    u8 *g;
    volatile u32 *dma;
    s16 palette[16];
    s16 *pal;
    u16 *table;
    u32 off;
    u32 counter;
    s32 i;
    u32 r;
    u32 gch;
    u32 b;
    s32 idx;
    u32 *callback;

    work = source + 4;
    source = *(u8 **)(self + 0x6C);
    sprite = *(u8 **)(self + 0x38);
    workCopy = work;
    sub_0806C5EC(self, sprite, work, workCopy);

    g = (u8 *)0x02025FF0;
    off = 0x14A8;
    counter = *(u32 *)(g + off) + 1;
    *(u32 *)(g + off) = counter;

    pal = palette;
    table = (u16 *)0x08521F10;
    for (i = 15; i >= 0; i--) {
        i = *table;
        r = (((u16)i & 0x1F) * counter) >> 4;
        gch = ((((u16)i & 0x3E0) >> 5) * counter) >> 4;
        b = ((((u16)i & 0x7C00) >> 0xA) * counter) >> 4;
        if (r > 0x1F) {
            r = 0x1F;
        }
        if (gch > 0x1F) {
            gch = 0x1F;
        }
        if (b > 0x1F) {
            b = 0x1F;
        }
        *pal = (s16)(r | (gch << 5) | (b << 0xA));
        pal++;
        table++;
    }

    dma = (volatile u32 *)0x040000D4;
    dma[0] = (u32)palette;
    dma[1] = 0x05000140;
    dma[2] = 0x80000010;
    (void)dma[2];

    if (counter > 0x80) {
        sub_08010320(*(u8 *)(g + 8));
        idx = (*(s16 *)(self + 0x22)) * 2;
        *(u8 *)(self + idx + 0x19) = 0;
        callback = (u32 *)0x08671BB0;
        sub_080C31E4(self + 0x18, self + 0x22, (s32)*callback);
    }
    sub_0806C6B0(self, sprite, work, workCopy);
}
