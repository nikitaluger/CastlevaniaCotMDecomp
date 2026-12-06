extern u16 D_080CF8B0[];
struct InnerA30 { u8 pad[6]; u16 a,b,c,d; };
struct OuterA30 { u8 pad[0x28]; struct InnerA30 * volatile ptr; };
void sub_08047A30(void *arg0, struct OuterA30 *arg1) {
    u16 *p = D_080CF8B0;
    u16 v = *(u16 *)((u8 *)arg0 + 0x28);
    switch (v) {
    case 0x23: p += 4; break;
    case 0x2A: p += 8; break;
    }
    arg1->ptr->a = p[0];
    arg1->ptr->b = p[1];
    arg1->ptr->c = p[2];
    arg1->ptr->d = p[3];
}
