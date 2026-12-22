typedef struct Slot {
    u32 f0;
    u16 f4;
    s16 next;
} Slot;

typedef struct {
    u8 pad0[0xC];
    u16 indexA;
    u16 indexB;
    u8 pad1[8];
    Slot slots[0x20];
    Slot *chain[1];
} Work;

extern Slot gPoolNodeBase[];
Slot *allocPoolNode(void);

void promoteSlotChain(void)
{
    Work *w;
    Slot *p_1;
    Slot *p_2;
    Slot *q;
    Slot *q_gc;
    Slot *n;
    u16 temp;
    w = (Work *)0x02021E90;

    temp = w->indexA;
    do { do { if (w->chain[temp] != NULL) {
        p_1 = w->chain[w->indexA];
        p_1->f0 = 0;
        while (p_1->next != -1) {
            { Slot *__fence_p_1; do { __fence_p_1 = p_1; } while (0); p_2 = &w->slots[__fence_p_1->next]; }
            do { do { p_2->f0 = 0; } while (0); } while (0);
        }
    } } while (0); } while (0);

    if (w->chain[w->indexB] != NULL) {
        q = w->chain[w->indexB];
        q_gc = q;
        q = NULL;
        p_1 = allocPoolNode();
        w->chain[w->indexA] = p_1;
        p_1->f0 = q_gc->f0;
        p_1->f4 = q_gc->f4;
        if (q_gc->next == -1) {
            p_1->next = -1;
        } else {
            loop_0: {
                q_gc = &gPoolNodeBase[q_gc->next];
                n = allocPoolNode();
                p_1->next = n - gPoolNodeBase;
                p_1 = n;
                p_1->f0 = q_gc->f0;
                p_1->f4 = q_gc->f4;
            } if (q_gc->next != -1) { goto loop_0; }
            p_1->next = -1;
        }
    }
}
