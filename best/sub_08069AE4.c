extern void sub_0806C5EC(void *, void *, void *, void *);
extern void sub_0806C6B0(void *, void *, void *, void *);
extern void writeSaveSlot(u8);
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
    s32 i;
    u32 r;
    u32 gch;
    u32 b;
    s32 idx;
    u32 *callback;

    source = *(u8 **)(self + 0x6C);
    work = source + 4;
    sprite = *(u8 **)(self + 0x38);
    workCopy = work;
    loop_goto_1:
    {
 sub_0806C5EC(self, sprite, work, workCopy);
    }
    if (0)
    {
        goto loop_goto_1;
    }

    g = (u8 *)0x02025FF0;
    off = 0x14A8;
    *(u32 *)(g + off) = (*(u32 *)(g + off) + 1);

    pal = palette;
    table = (u16 *)0x08521F10;
    for (i = 15; i >= 0; i--) {
        u16 temp;
        do { do { i = *table; } while (0); } while (0);
        do { temp = (u16)i; } while (0);
        r = ((temp & 0x1F) * (*(u32 *)(g + off) + 1)) >> 4;
        b = ((((u16)i & 0x7C00) >> 0xA) * (*(u32 *)(g + off) + 1)) >> 4;
        gch = ((((u16)i & 0x3E0) >> 5) * (*(u32 *)(g + off) + 1)) >> 4;
        if (r > 0x1F) {
            r = 0x1F;
        }
        if (gch > 0x1F) {
            gch = 0x1F;
        }
        if (b > 0x1F) {
            b = 0x1F;
        }
        *pal = (s16)((gch << 5) | (r | (b << 0xA)));
        pal++;
        table++;
    }

    dma = (volatile u32 *)0x040000D4;
    dma[0] = (u32)palette;
    dma[1] = 0x05000140;
    dma[2] = 0x80000010;
    (void)dma[2];

    if (*(u32 *)(g + off) > 0x7F) {
        writeSaveSlot(*(u8 *)(g + 8));
        *(u8 *)(self + ((*(s16 *)(self + 0x22)) * 2) + 0x19) = 0;
        callback = (u32 *)0x08671BB0;
        sub_080C31E4(self + 0x18, self + 0x22, (s32)*callback);
    }
    sub_0806C6B0(self, sprite, work, workCopy);
}
