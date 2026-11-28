extern u32 D_08102ED4[];
extern u32 D_08102EE0[];
void setFacingDirection(void *subject, u32 worldX);
u32 sub_080BE8D4(void);
u32 sub_080BE938(void);

void sub_080BAD30(void *arg0) {
    u8 *work = *(u8 **)((u8 *)arg0 + 0x3C);
    u8 *layer = work + 0x48;
    u8 *subject = *(u8 **)((u8 *)arg0 + 0x4C);
    u32 snappedX;

    *(u32 *)(layer + 0x5C) = sub_080BE8D4();
    *(u32 *)(layer + 0x60) = sub_080BE938();

    snappedX = D_08102ED4[*(u32 *)(layer + 0x5C)];
    *(u32 *)(work + 0x08) = snappedX;
    *(u32 *)(work + 0x0C) = D_08102EE0[*(u32 *)(layer + 0x60)];

    setFacingDirection(subject, snappedX);
}
