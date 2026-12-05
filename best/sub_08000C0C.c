typedef struct {
    void *f0;
    void *f4;
} Slot;

void *sub_08000C0C(void *arg0)
{
    Slot *p;
    Slot *end;

    p = (Slot *)0x02004060;
    end = p + 0x80;
    for (; p < end; p++) {
        if (p->f4 == 0) {
            p->f4 = arg0;
            p->f0 = 0;
            return p;
        }
    }
    return 0;
}
