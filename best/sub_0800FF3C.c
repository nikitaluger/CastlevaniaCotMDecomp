extern void sub_0806D7F4(s32 a);
extern s32 sub_0806DDF4(void);
extern void sub_0806D894(void);
extern void sub_0806D8C0(void);
extern void sub_0806D81C(s32 a);
extern void sub_0806D860(s32 a);
extern s32 divideInt(s32 a, s32 b);

s32 sub_0800FF3C(s32 id)
{
    u8 *b;
    s32 v;

    b = (u8 *)0x02025368;
    v = 1;

    switch (id) {
    case 0x29:
        if (*(u32 *)(b + 0x2C4) == *(u32 *)(b + 0x2C8)) {
            return v;
        }
        sub_0806D7F4(0x140000);
        break;
    case 0x2A:
        if (*(u32 *)(b + 0x2C4) == *(u32 *)(b + 0x2C8)) {
            return v;
        }
        sub_0806D7F4(0x320000);
        break;
    case 0x2B:
        if (*(u32 *)(b + 0x2C4) == *(u32 *)(b + 0x2C8)) {
            return v;
        }
        sub_0806D7F4(0x640000);
        break;
    case 0x2C:
        if (*(u32 *)(b + 0x2C4) == *(u32 *)(b + 0x2C8)) {
            return v;
        }
        sub_0806D7F4(0xFA0000);
        break;
    case 0x2D:
        if (*(u32 *)(b + 0x2C4) == *(u32 *)(b + 0x2C8)) {
            return v;
        }
        sub_0806D7F4(0x0F270000);
        break;
    case 0x2E:
        if ((sub_0806DDF4() & 0xFF) != 2) {
            return v;
        }
        sub_0806D894();
        break;
    case 0x2F:
        if ((sub_0806DDF4() & 0xFF) != 4) {
            return v;
        }
        sub_0806D8C0();
        break;
    case 0x30:
        if (*(u32 *)(b + 0x2CC) == *(u32 *)(b + 0x2D0)) {
            return v;
        }
        sub_0806D81C(divideInt(*(u32 *)(b + 0x2D0) * 3, 10));
        break;
    case 0x31:
        if (*(u32 *)(b + 0x2CC) == *(u32 *)(b + 0x2D0)) {
            return v;
        }
        sub_0806D81C(divideInt(*(u32 *)(b + 0x2D0) * 5, 10));
        break;
    case 0x32:
        if (*(u32 *)(b + 0x2CC) == *(u32 *)(b + 0x2D0)) {
            return v;
        }
        sub_0806D81C(0x0F270000);
        break;
    case 0x33:
        if (*(s16 *)(b + 0x2D4) == *(s16 *)(b + 0x2D6)) {
            return v;
        }
        sub_0806D860(10);
        break;
    case 0x34:
        if (*(s16 *)(b + 0x2D4) == *(s16 *)(b + 0x2D6)) {
            return v;
        }
        sub_0806D860(25);
        break;
    case 0x35:
        if (*(s16 *)(b + 0x2D4) == *(s16 *)(b + 0x2D6)) {
            return v;
        }
        sub_0806D860(50);
        break;
    case 0x36:
        if (*(s16 *)(b + 0x2D4) == *(s16 *)(b + 0x2D6)) {
            return v;
        }
        sub_0806D860(100);
        break;
    }

    return v;
}
