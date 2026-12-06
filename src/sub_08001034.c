typedef struct {
    u32 f0;
    u32 f4;
} Slot;

void *sub_08001034(void)
{
    Slot *p;
    Slot *end;
    Slot *limit;
    Slot *base;

    base = (Slot *)0x02021EA8;
    p = base + 1;
    if (p == 0)
        p = base + 1;
    end = base + 0x20;
    if (p < end) {
        limit = end;
        do {
            if (p->f0 == 0)
                return p;
            p++;
        } while (p < limit);
    }
    return 0;
}
