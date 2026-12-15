extern u8 *allocSpriteObject(void);
extern s32 allocWorkSlot(u8 *entity, s32 heapId, s32 size, s32 slot);
extern void sub_080C31E0(s32, s32);
extern void startScriptStep(void *, void *, s32);
extern u8 *sub_08015914(void);
extern void sub_0808FB6C(void *);
extern void sub_0808FB8C(void *);
extern void sub_0801131C(void *, void *, void *);
extern s32 sub_0808FC10(s32);
extern u8 gMainWorkspace[];
extern u8 gCameraState[];
extern u8 D_08100340[];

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

void sub_0808F694(u8 *a)
{
    u8 *src;
    u8 *sprite;
    u8 *work;
    u8 *stateTail;
    u8 *obj;
    s32 check;
    int new_var;
    short zero;
    u32 offset;
    u8 *workspace;
    u8 *coordTable;
    u8 *coordXPtr;
    u32 coordIdx;
u32 __repair_phase_coordIdx;
    
    u32 yAdj;
    
    u8 command;
    u8 *callbacks;
    u8 *entry;
    u8 *entry_b1;
    s32 byteIdx;
    u8 *script;

    src = *(u8 **)(a + 0xAC);
    sprite = allocSpriteObject();
    if (sprite == 0) {
        sub_080C31E0((s32)a, *(u32 *)(a + 0x24));
        return;
    }
    *(u32 *)(a + 0x38) = (u32)sprite;
    allocWorkSlot(a, 0, 0x2C, 0);
    work = *(u8 **)(a + 0x3C);
    new_var = 0x18C2;
    if (work == 0) {
        sub_080C31E0((s32)a, *(u32 *)(a + 0x24));
        return;
    }
    stateTail = work + 0x18;
    *(u32 *)(work + 8) = *(u32 *)(a + 0x24);
    *(u32 *)(a + 0x24) = (u32)sub_0808FB6C;
    {
        s16 *p;
        p = *(s16 **)(src + 4);
        *(u32 *)(work + 0xC) = (u32)((s32)p[0] << 16);
        *(u32 *)(work + 0x10) = (u32)((s32)p[1] << 16);
    }
    workspace = gMainWorkspace;
    offset = new_var;
    {
        u8 *flagPtr;
        u16 flags;
        flagPtr = workspace + offset;
        coordIdx = *(u16 *)sprite; flags = coordIdx | *(u16 *)flagPtr;
        zero = 0;
        *(u16 *)sprite = flags;
    }
    *(u32 *)(sprite + 0x1C) = 0x8000000C;
    coordTable = gCameraState;
    offset -= 0x1A;
    {
        u8 *roomIndex;
        roomIndex = workspace + offset;
        coordIdx = ((u32)*roomIndex + 1) * 0x40;
        coordXPtr = coordTable + 0x1278;
        offset = *(u32 *)(coordXPtr + coordIdx);
        *(u32 *)(sprite + 0x14) = *(u32 *)(work + 0xC) - ((offset + 0x8000) & 0xFFFF0000);
        __repair_phase_coordIdx = ((u32)*roomIndex + 1) * 0x40;
        coordTable += 0x127C;
        yAdj = *(u32 *)(coordTable + __repair_phase_coordIdx);
        __repair_phase_coordIdx = *(u32 *)(work + 0x10) - ((yAdj + 0xFFFF8000) & 0xFFFF0000);
        *(u32 *)(sprite + 0x18) = __repair_phase_coordIdx;
    }
    check = sub_0808FC10(__repair_phase_coordIdx);
    *(u32 *)work = (u32)check;
    if (check < 0) {
        sub_080C31E0((s32)a, *(u32 *)(a + 0x24));
        return;
    }
    sub_0801131C(sprite, stateTail, (void *)(D_08100340 + check * 12));
    obj = sub_08015914();
    *(u32 *)(work + 4) = (u32)obj;
    if (obj == 0) {
        sub_080C31E0((s32)a, *(u32 *)(a + 0x24));
        return;
    }
    ((struct TrackerFields *)obj)->f1 = 7;
    ((struct TrackerFields *)(*(u32 *)(work + 4)))->f2 = (u16)zero;
    ((struct TrackerFields *)(*(u32 *)(work + 4)))->f4 = (u16)((s16 **)(src + 4))[0][0];
    ((struct TrackerFields *)(*(u32 *)(work + 4)))->f6 = (u16)(((s16 **)(src + 4))[0][1] + 1);
    ((struct TrackerFields *)(*(u32 *)(work + 4)))->f8 = 6;
    ((struct TrackerFields *)(*(u32 *)(work + 4)))->fA = 0x28;
    ((struct TrackerFields *)(*(u32 *)(work + 4)))->fC = (u32)a;
    *(u16 *)(work + 0x14) = zero;
    *(u16 *)(work + 0x16) = zero;
    *(u32 *)(a + 0x9C) = (u32)sub_0808FB8C;
    if (((s16 **)(src + 4))[0][3] & 1) {
        *(u16 *)(sprite + 2) |= 0x10;
    }
    *(u16 *)(a + 2) |= 0x1000;
    entry = (u8 *)((u32)(*(s16 *)(a + 0x22)) * 2 + (u32)a);
    *(u8 *)(entry + 0x19) = 0;
    callbacks = (u8 *)0x08671BB0;
    startScriptStep(a + 0x18, a + 0x22, *(s32 *)callbacks);
    entry_b1 = (u8 *)((u32)(*(s16 *)(a + 0x22)) * 2 + (u32)a);
    *(u8 *)(entry_b1 + 0x19) = *(u8 *)(entry_b1 + 0x19) + 1;
    byteIdx = *(s16 *)(a + 0x22) * 2;
    script = a + 0x18;
    command = *(u8 *)((u32)script + (u32)byteIdx);
    sub_080C31E0((s32)a, *(u32 *)(*(u32 *)(a + 0x14) + command * 4));
}
