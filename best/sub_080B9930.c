typedef struct {
    u32 unk_00[0x2B];
    u32 unk_AC;
    u32 unk_B0[0xC];
    u32 unk_38;
    u32 unk_3C;
    u32 unk_4C;
    u8 unk_2A;
    u32 unk_24;
} Entity;

extern void sub_0800355C(u32 a);
extern void sub_0800168C(void *a, u32 b, u32 c, u32 d);
extern void sub_08014288(void *a,  u32 b);
extern void sub_08097D18(void *a, u32 b, u32 c);
extern void sub_08097EB4(u32 a);
extern u32 sub_08016190(u32 a);
extern void sub_080C31E0(void *a, u32 b);

void sub_080B9930(Entity *obj)
{
    u32 sl = (u32)obj;
    u32 r4, r6, r7, r8;
    u8 *ptr;
    u32 arg2, arg3;
    u32 temp;

    temp = *(u32 *)((u8 *)obj + 0xAC);
    if (sl == 0)
        return;

    r7 = temp;
    sub_0800355C(r7);

    r7 = (u32)obj;
    *(u32 *)(r7 + 0x38) = sl;

    sub_0800168C((void *)r7, 0, 0xD8, 0);

    if (*(u32 *)(r7 + 0x3C) == 0)
        return;

    sub_0800168C((void *)r7, 0, 0x38, 1);

    if (*(u32 *)(r7 + 0x4C) == 0)
        return;

    ptr = (u8 *)sl + 0x2A;
    *ptr &= 0xBF;

    r6 = *(u32 *)(r7 + 0x3C);
    r8 = r6 + 0x48;

    arg3 = *(u32 *)(r7 + 0x4C);
    arg2 = 0x01D30810;
    sub_08014288((void *)r7,  r6);

    sub_08097D18((void *)sl, r6, r4);
    sub_08097EB4(0xB2B80000);
    r4 = sub_08016190(0x2E20080C);

    *(u32 *)(r6 + 0x28) = r4;
    if (r4 != 0)
    {
        sub_080C31E0((void *)r7, *(u32 *)(r7 + 0x24));
    }
}
