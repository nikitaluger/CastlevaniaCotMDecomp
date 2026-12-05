extern u8 gGameStatus[];
extern u8 gMainWorkspace[];
extern u8 D_02025FF0[];
extern u32 gRoomCounterAdjustTable[];
extern u16 D_080E008C[];

extern void *spawnEntity(void *, s32, s32, s32);
extern void recordSpawnEvent(void);
extern void setEntityForm(void *, void *, s32);

typedef struct { u16 v; } Field_u16;
typedef struct { u32 v; } Field_u32;
s32 sub_08084500(u8 *a1, u8 *a0, u8 *a2, u8 *a3)
{
int __repair_literal;

    s8 *__base_gMainWorkspace;
    u8 *gs;
    s32 v;
    s32 v_p;
    s32 hoisted_const;
    s32 b;
    s32 b_1;
    s32 b_0x49;
    s32 off;
    void *sp;


    gs = gGameStatus;
    {  }
    hoisted_const = 128;

    v = D_02025FF0[0x14ED];
    D_02025FF0[0x14EE] = v;
    v_p = D_02025FF0[0x14EE];
    v_p -= 0x21;
    switch (v_p)
    {
    case 0:
    case 9:
        sp = spawnEntity(a1, 0x34, 0x0A, 0x12);
        if (sp) (*((u16 *) (((char *) ((u8 *)sp + 0x7C)) + 0x0))) = 0;
        recordSpawnEvent();
        break;
    case 8:
        sp = spawnEntity(a1, 0x34, 0x0A, 0x12);
        if (sp) (*((u16 *) (((char *) ((u8 *)sp + 0x7C)) + 0x0))) = 0x1000;
        break;
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x45:
    case 0x46:
    case 0x47:
    case 0x49:
        if (*(u32 *)(a2 + 0xD0) || *(u32 *)(a2 + 0xD4) ||
            *(u32 *)(a2 + 0xD8) || *(u32 *)(a2 + 0xDC))
        {
            s32 b_a1;
            s32 temp;
            { recordSpawnEvent(); }
            b_0x49 = *(u8 *)&((u32 *)gs)[0xC1];
            temp = (b_0x49 - 1) * 12;
            b_a1 = temp + ((gs[0x305]) - 1) * 120 + 4;
            __repair_literal = (((Field_u32 *) ((u8 *)gRoomCounterAdjustTable + b_a1))->v); ((u32 *)gs)[0xB3] -= __repair_literal;
            *(u32 *)(a2 + 0xB8) = 0;
            { setEntityForm(a0, a2, 0x18); }
            if (*(u32 *)(a2 + 0x40) == 0) return 0x13;
            *(u32 *)(a3 + 8) = 0;
            return 0x12;
        }
        break;
    case 0x43:
    case 0x44:
    case 0x48:
    case 0x70:
    case 0x71:
    case 0x72:
    case 0x73:
    case 0x74:
    case 0x75:
    case 0x76:
    case 0x77:
    case 0x78:
    case 0x79:
        if (*(u32 *)(a2 + 0xD0) || *(u32 *)(a2 + 0xD4) ||
            *(u32 *)(a2 + 0xD8) || *(u32 *)(a2 + 0xDC))
        {
            do { recordSpawnEvent();
            b_1 = *(u8 *)&((u32 *)gs)[0xC1];
            b = (b_1 - 1) * 12 + ((gs[0x305]) - 1) * 120 + 4;
            ((u32 *)gs)[0xB3] -= (((Field_u32 *) ((u8 *)gRoomCounterAdjustTable + b))->v);
            *(u32 *)(a3 + 8) = 0; } while (0);
            *(u32 *)(a3 + 0xC) = 0;
            *(u32 *)(a2 + 0x8C) = 1;
            return 0x2D;
        }
        break;
    case 0x80:
        if (*(u32 *)(a2 + 0x40) == 1)
        {
            s16 *flag;
            do { do { do { do { do { flag = (gs + 0x8C) + (hoisted_const - 128); } while (0); } while (0); } while (0); } while (0); } while (0);
            b = 4 * gs[0x2D8]; b += 24 * (s16)flag[0] + 0x14;
            if (*(s16 *)(gs + 0x2D4) < (s32)*(u32 *)(gs + b)) break;
            if (*(u32 *)(a2 + 0xD0) || *(u32 *)(a2 + 0xD4) ||
                *(u32 *)(a2 + 0xD8) || *(u32 *)(a2 + 0xDC))
            {
                recordSpawnEvent();
                __base_gMainWorkspace = gMainWorkspace;
                *(u32 *)(__base_gMainWorkspace + 0x14FC) = 1;
                *(u32 *)(__base_gMainWorkspace + 0x14F4) = 0;
                *(u32 *)(a3 + 8) = 0;
                *(u32 *)(a3 + 0xC) = 0;
                *(s16 *)(gs + 0x2D4) -= (s32)*(u32 *)(gs + (4 * gs[0x2D8] + (24 * (s32)*flag + 0x14)));
                *(u32 *)(a2 + 0x8C) = 1;
                b = gs[0x2D8];
                if (b <= 4)
                {
__repair_literal = 2;

                    if (b >= __repair_literal)
                    ;
                else if (b == 1)
                    *(u32 *)(a2 + 0xB8) = 0;
                else
                    *(u32 *)(a2 + 0xB8) = 0;
                } else {
                    { if (b == 5) *(u32 *)(a2 + 0xB8) = 0x40;
                    else *(u32 *)(a2 + 0xB8) = 0; }
                }
                return D_080E008C[gs[0x2D8]];
            }
        }
        break;
    default:
        break;
    }
    return 0;
}
