struct WS_FIELDS { u8 _0[0x18A8]; u8 roomIdx; u8 _pad[0x19]; u16 flags; };
extern struct WS_FIELDS gMainWorkspace;
struct CamEntry { s32 x; s32 y; u8 _pad[0x38]; };
struct CS_1278 { u8 _0[0x1278]; struct CamEntry cams[1]; };
extern struct CS_1278 gCameraState;
extern u8 *allocSpriteObject(void);
extern s32 allocWorkSlot(u8 *, s32, s32, s32);
extern s32 getTrackedSpriteBehaviorIndex(s32);
extern u8 *sub_08015914(void);
extern void sub_080C31E0(u8 *, s32);
extern void sub_080C31E4(void *, void *, s32);
extern void sub_08094324(void);
extern void releaseTrackerAndDispatch(void);
extern void sub_08092374(void);
extern void sub_0801131C(void *, void *, void *);
extern u32 gTrackedSpriteMotionTable[];
extern u8 gTrackedSpriteInitTable[];
extern s32 gMainObjTimerCallbacks;

struct TrackerFields { u8 f0; u8 f1; u16 f2; u16 f4; u16 f6; u16 f8; u16 fA; u32 fC; };

void sub_08091EE0(u8 *a)
{
    u8 *source;
    u8 *sprite;
    u8 *work;
    u8 *stateTail;
    u8 *obj;
    s16 *params;
    struct WS_FIELDS *wsPtr;
    struct CS_1278 *camPtr;
    u8 *cmdPtr;
    u32 idx;
u32 __repair_phase_idx;
    u32 xAdj;
    u32 yAdj;
    s32 check;
s32 __repair_phase_check;
    s32 diffY;
    
    s32 __repair_slot_2;
    u8 command;
    s32 *callbacks;
    s32 zero;
s32 __repair_phase_zero;
    u8 *temp;

    temp = *(u8 **)(a + 0xAC);
    source = temp;
    sprite = allocSpriteObject();
    if (sprite == 0) goto fail;
    *(u32 *)(a + 0x38) = (u32)sprite;
    do { allocWorkSlot(a, 0, 0x38, 0); } while (0);
    work = *(u8 **)(a + 0x3C);
    if (work == 0) goto fail;
    stateTail = work + 0x24;
    *(u32 *)(work + 0x18) = *(u32 *)(a + 0x24);
    *(u32 *)(a + 0x24) = (u32)releaseTrackerAndDispatch + 1;
    params = *(s16 **)(source + 4);
    *(u32 *)(work + 4) = (u32)((s32)params[0] << 16);
    *(u32 *)(work + 8) = (u32)((s32)params[1] << 16);
    {
        u8 *flagPtr;
        wsPtr = &gMainWorkspace;
        flagPtr = (u8 *)wsPtr;
        flagPtr += 0x18C2;
        {
            u16 flags = *(u16 *)sprite;
            flags |= *(u16 *)flagPtr;
            zero = 0;
            *(u16 *)sprite = flags;
        }
    }
    *(u32 *)(sprite + 0x1C) = 0x8000000C;
    camPtr = &gCameraState;
    /*__repair_chain_scope*/loop_goto_1:
    {
 idx = wsPtr->roomIdx;
    xAdj = camPtr->cams[idx + 1].x;
    }
    if (0)
    {
        goto loop_goto_1;
    }
    *(u32 *)(sprite + 0x14) = *(u32 *)(work + 4) - ((xAdj + 0x8000) & 0xFFFF0000);
    /*__repair_chain_scope*/__repair_phase_idx = wsPtr->roomIdx;
    yAdj = camPtr->cams[__repair_phase_idx + 1].y;
    diffY = *(u32 *)(work + 8) - ((yAdj + 0xFFFF8000) & 0xFFFF0000);
    *(u32 *)(sprite + 0x18) = diffY;
    check = getTrackedSpriteBehaviorIndex(diffY);
    *(u32 *)work = (u32)check;
    if (check < 0) goto fail;
    obj = sub_08015914();
    *(u32 *)(work + 0x1C) = (u32)obj;
    if (obj == 0) goto fail;
    goto main;
fail:
    sub_080C31E0(a, *(s32 *)(a + 0x24));
    return;
main:
    *(u32 *)(work + 0x20) = (u32)&gTrackedSpriteMotionTable[(*(u16 **)(source + 4))[3]];
    ((struct TrackerFields *)(*(u8 **)(work + 0x1C)))->f1 = 7;
    ((struct TrackerFields *)(*(u8 **)(work + 0x1C)))->f2 = (u16)zero;
    ((struct TrackerFields *)(*(u8 **)(work + 0x1C)))->f4 = (*(u16 **)(source + 4))[0];
    ((struct TrackerFields *)(*(u8 **)(work + 0x1C)))->f6 = (*(u16 **)(source + 4))[1] + 1;
    ((struct TrackerFields *)(*(u8 **)(work + 0x1C)))->f8 = 0x10;
    ((struct TrackerFields *)(*(u8 **)(work + 0x1C)))->fA = 0xA;
    ((struct TrackerFields *)(*(u8 * volatile *)(work + 0x1C)))->fC = (u32)a;
    *(u16 *)(work + 0xC) = (u16)zero;
    *(u16 *)(work + 0xE) = (u16)zero;
    *(u32 *)(work + 0x10) = *(u32 *)(work + 8);
    *(u32 *)(work + 0x14) = *(u32 *)(work + 8);
    __repair_phase_check = *(s32 *)work;
    do { sub_0801131C(sprite, stateTail, (void *)(gTrackedSpriteInitTable + __repair_phase_check * 3 * 4)); } while (0);
    *(u32 *)(a + 0x9C) = (u32)sub_08092374 + 1;
    *(u16 *)(a + 2) |= 0x1000;
    zero = *(s16 *)(a + 0x22);
    *(u8 *)(a + 0x19 + zero * 2) = 0;
    callbacks = &gMainObjTimerCallbacks;
    zero = *(s16 *)(a + 0x22);
    cmdPtr = a + 0x18;
    sub_080C31E4(cmdPtr, a + 0x22, *callbacks);
    __repair_slot_2 = *(s16 *)(a + 0x22);
    *(u8 *)(a + 0x19 + __repair_slot_2 * 2) += 1;
    __repair_phase_zero = *(s16 *)(a + 0x22);
    command = cmdPtr[(__repair_phase_zero << 1)];
    sub_080C31E0(a, *(u32 *)(*(u32 *)(a + 0x14) + command * 4));
}
