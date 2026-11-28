extern u8 *allocSpriteObject(void);
extern s32 allocWorkSlot(u8 *, s32, s32, s32);
extern s32 sub_08094B84(s32);
extern u8 *sub_08015914(void);
extern void sub_080C31E0(s32, s32);
extern void sub_080C31E4(void *, void *, s32);
extern void sub_08094B44(void);
extern void sub_08094B65(void);
extern u8 gMainWorkspace[];
extern u8 gCameraState[];
extern u32 D_0866FA78[];
extern u8 D_08100860[];

struct TrackerFields {
    u8 f0;
    u8 f1;
    u16 f2;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fA;
    u32 fC;
};
struct WorkState {
    u32 status;
    struct TrackerFields *tracker;
    u32 field8;
};

void sub_080943D4(u8 *a)
{
    u8 *src;
    u8 *sprite;
    u8 *work;
    struct WorkState *stateTail;
    u8 *obj;
    s16 *params;
    s16 *params_w1;
    u32 idx;
    u32 xAdj;
    u32 yAdj;
    s32 check;
    short zero;
    u32 checkVal;
    u8 command;
    s32 slot_w1;
    s32 slot_w2;
    s32 *callbacks;
    u8 *workspace;

    src = *(u8 **)(a + 0xAC);
    sprite = allocSpriteObject();
    if (sprite == 0)
        {
          sub_080C31E0((s32)a, *(u32 *)(a + 0x24));
        goto done;
        }
    *(u32 *)(a + 0x38) = (u32)sprite;
    allocWorkSlot(a, 0, 0x44, 0);
    work = *(u8 **)(a + 0x3C);
    if (work == 0)
        {
          sub_080C31E0((s32)a, *(u32 *)(a + 0x24));
        goto done;
        }
    *(u32 *)(work + 0x24) = *(u32 *)(a + 0x24);
    *(u32 *)(a + 0x24) = (u32)sub_08094B44;
    params = *(s16 **)(src + 4);
    *(u32 *)(work + 8) = (u32)((s32)params[0] << 16);
    *(u32 *)(work + 0xC) = (u32)((s32)params[1] << 16);
    workspace = gMainWorkspace;
    {
        u8 *flagPtr;
        flagPtr = workspace;
        flagPtr += 0x18C2;
        {
            u16 flags = *(u16 *)sprite | *(u16 *)flagPtr;
            zero = 0;
            *(u16 *)sprite = flags;
        }
    }
    *(u32 *)(sprite + 0x1C) = 0x0800000C;
    {
        u8 *animIndexPtr;
        u8 *coordTable;
        u8 *coordXPtr;
        u32 coordIdx;
        u32 xAdj;
        u32 yAdj;
        s32 diffY;

        coordTable = gCameraState;
        animIndexPtr = workspace;
        animIndexPtr += 0x18A8;
        coordIdx = ((u32)*animIndexPtr + 1) * 0x40;
        coordXPtr = coordTable + 0x1278;
        xAdj = *(u32 *)(coordXPtr + coordIdx);
        *(u32 *)(sprite + 0x14) = *(u32 *)(work + 8) - ((xAdj + 0x8000) & 0xFFFF0000);
        coordIdx = ((u32)*animIndexPtr + 1) * 0x40;
        coordTable += 0x127C;
        yAdj = *(u32 *)(coordTable + coordIdx);
        *(u32 *)(sprite + 0x18) = *(u32 *)(work + 0xC) - ((yAdj + 0xFFFF8000) & 0xFFFF0000);
        diffY = *(u32 *)(sprite + 0x18);
        stateTail = (struct WorkState *)(work + 0x34);
        check = sub_08094B84(diffY);
        *(u32 *)(work + 0x34) = (u32)check;
        if (check < 0)
            {
              sub_080C31E0((s32)a, *(u32 *)(a + 0x24));
            goto done;
            }
    }
    obj = sub_08015914();
    stateTail->tracker = (struct TrackerFields *)obj;
    if (obj == 0)
        {
          sub_080C31E0((s32)a, *(u32 *)(a + 0x24));
        goto done;
        }
    goto main;
main:
    stateTail->tracker->f1 = 7;
    stateTail->tracker->f2 = (u16)zero;
    params_w1 = *(s16 **)(src + 4);
    stateTail->tracker->f4 = (u16)params_w1[0];
    stateTail->tracker->f6 = (u16)(params_w1[1] + 1);
    stateTail->tracker->f8 = 0x10;
    stateTail->tracker->fA = 8;
    stateTail->tracker->fC = (u32)a;
    stateTail->field8 = 0;
    *(u16 *)(work + 4) = 0x10;
    /*__repair_chain_scope*/do { checkVal = (u32)stateTail->status;
    *(u32 *)(sprite + 0x24) = *(u32 *)(&D_0866FA78[(unsigned short)checkVal]); } while (0);
    /*__repair_chain_scope*/do { *(u16 *)(sprite + 0x28) = *(u16 *)(&D_08100860[checkVal * 10]); } while (0);
    *(u32 *)(a + 0x9C) = (u32)sub_08094B65;
    *(u16 *)(a + 2) |= 0x1000;
    zero = *(s16 *)(a + 0x22);
    *(u8 *)(a + 0x19 + zero * 2) = 0;
    callbacks = (s32 *)0x08671BB0;
    sub_080C31E4(a + 0x18, a + 0x22, *callbacks);
    slot_w1 = *(s16 *)(a + 0x22);
    *(u8 *)(a + 0x19 + slot_w1 * 2) += 1;
    slot_w2 = *(s16 *)(a + 0x22);
    command = *(u8 *)(a + 0x18 + slot_w2 * 2);
    sub_080C31E0((s32)a, *(u32 *)(*(u32 *)(a + 0x14) + command * 4));
done:
    return;
}
