typedef struct {
    volatile u32 src;
    volatile u32 dst;
    volatile u32 cnt;
} Dma3Regs;

void sub_0800349C(void)
{
    if ((*(u8 *)0x0300291C & 2) == 0) {
        ((Dma3Regs *)0x040000D4)->src = 0x03002930;
        ((Dma3Regs *)0x040000D4)->dst = 224 << 19;
        ((Dma3Regs *)0x040000D4)->cnt = 0x84000100;
        (void)((Dma3Regs *)0x040000D4)->cnt;
    }
}
