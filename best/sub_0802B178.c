
extern u16 D_080CE9C0[];
extern u16 D_080CE9C8[];
extern u16 D_080CE9D0[];
extern u16 D_080CE9D8[];
extern u16 D_080CE9E0[];

void sub_0802B178(void *arg0, void *arg1)
{
    u16 *boxParams = D_080CE9C0;
    u16 idx = *(u16 *)((u8 *)arg0 + 0x28);

    switch (idx) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        boxParams = D_080CE9E0;
        break;
    case 10:
        boxParams = D_080CE9C8;
        break;
    case 11:
    case 12:
        boxParams = D_080CE9E0;
        break;
    case 13:
        boxParams = D_080CE9D0;
        break;
    case 14:
    case 15:
        boxParams = D_080CE9E0;
        break;
    case 16:
        boxParams = D_080CE9D8;
        break;
    case 17:
    case 18:
    case 19:
        boxParams = D_080CE9E0;
        break;
    case 20:
        boxParams = D_080CE9D8;
        break;
    default:
        break;
    }

    {
        u8 *dst = *(u8 **)((u8 *)arg1 + 0x28);
        *(u16 *)(dst + 6) = boxParams[0];
        *(u16 *)(dst + 8) = boxParams[1];
        *(u16 *)(dst + 10) = boxParams[2];
        *(u16 *)(dst + 12) = boxParams[3];
    }
}
