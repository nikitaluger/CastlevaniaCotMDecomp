struct A1 { u8 f0; u8 f1; u16 f2; s32 f4; };
struct A0 { u8 pad[0x28]; u16 f28; };
struct AF { u16 duration; u16 frame; };

void sub_08010DF8(struct A0 *a0, struct A1 *a1, struct AF *arg2)
{
    struct AF *p;
    u16 v;
    u8 m;
    m = a1->f0 & 2;
    if (m != 0)
        return;
    if (++a1->f4 <= a1->f2)
        return;
    p = &arg2[a1->f1];
    
    if (((p->duration) & 0x8000) == 0)
    {
        a1->f2 = (p->duration);
        a1->f4 = 1;
        a1->f1++;
        a0->f28 = p->frame;
        return;
    }
    if (a1->f0 & 1)
    {
        a1->f1 = 0;
        v = arg2[0].duration;
        if ((v & 0x8000) == 0)
        {
            a1->f2 = v;
            a1->f4 = 1;
            a1->f1 = 1;
            a0->f28 = arg2[0].frame;
        }
    }
    else
    {
        a1->f0 |= 2;
    }
}
