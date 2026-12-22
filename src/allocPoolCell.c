typedef struct {
    void *f0;
    void *f4;
} Slot;

void *allocPoolCell(void *arg0)
{
    void *a;
    Slot *p;
    Slot *end;
    Slot *limit;

    p = (Slot *)0x02004060;
    if (p == 0)
        p = (Slot *)0x02004060;
    end = p + 0x80;
    if (p < end) {
        limit = end;
        a = arg0;
        do {
            if (p->f4 == 0) {
                p->f4 = a;
                p->f0 = 0;
                return p;
            }
            p++;
        } while (p < limit);
    }
    return 0;
}
