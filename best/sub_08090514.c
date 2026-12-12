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
extern void startScriptStep(void *, void *);
extern void sub_08094324(void);
extern void releaseTrackerAndDispatch(void);
extern void sub_08092374(void);
extern void sub_0801131C(void *, void *, void *);
extern u32 gTrackedSpriteMotionTable[];
extern u8 gTrackedSpriteInitTable[];
extern s32 gScriptCmdCallbackTable;

struct TrackerFields { u8 f0; u8 f1; u16 f2; u16 f4; u16 f6; u16 f8; u16 fA; u32 fC; };

void sub_08090514(u8 *entity)
{
    u8 *spawnParams;
    u8 *spriteObj;
    u8 *state;
    u8 *animTarget;
    u8 *tracker;
    s16 *coords;
    struct WS_FIELDS *ws;
    struct CS_1278 *camera;
    u8 *stepPtr;
    u32 scrollX;
    u32 scrollY;
    
    s32 screenY;
    
    s32 scratch;

    spawnParams = (*(u8 **)(entity + 0xAC));
    spriteObj = allocSpriteObject();
    if (spriteObj == 0) goto fail;
    *(u32 *)(entity + 0x38) = (u32)spriteObj;
    do { allocWorkSlot(entity, 0, 0x38, 0); } while (0);
    state = *(u8 **)(entity + 0x3C);
    if (state == 0) goto fail;
    animTarget = state + 0x24;
    *(u32 *)(state + 0x18) = *(u32 *)(entity + 0x24);
    *(u32 *)(entity + 0x24) = (u32)releaseTrackerAndDispatch + 1;
    coords = *(s16 **)(spawnParams + 4);
    *(u32 *)(state + 4) = (u32)((s32)coords[0] << 16);
    *(u32 *)(state + 8) = (u32)((s32)coords[1] << 16);
    {
        u8 *flagPtr;
        ws = &gMainWorkspace;
        flagPtr = (u8 *)ws;
        flagPtr += 0x18C2;
        {
            u16 flags = *(u16 *)spriteObj;
            flags |= *(u16 *)flagPtr;
            scratch = 0;
            *(u16 *)spriteObj = flags;
        }
    }
    *(u32 *)(spriteObj + 0x1C) = 0x8000000C;
    camera = &gCameraState;
    loop_goto_1:
    {
    scrollX = camera->cams[ws->roomIdx + 1].x;
    }
    if (0)
    {
        goto loop_goto_1;
    }
    *(u32 *)(spriteObj + 0x14) = *(u32 *)(state + 4) - ((scrollX + 0x8000) & 0xFFFF0000);
    camera = (void *) *(u32 *)(state + 8); screenY = (u32) camera - (((camera->cams[ws->roomIdx + 1].y) + 0xFFFF8000) & 0xFFFF0000);
    *(u32 *)(spriteObj + 0x18) = screenY;
    scrollY = getTrackedSpriteBehaviorIndex(screenY);
    *(u32 *)state = (u32)scrollY;
    if (scrollY < 0) goto fail;
    tracker = sub_08015914();
    *(u32 *)(state + 0x1C) = (u32)tracker;
    if (tracker == 0) goto fail;
    goto main;
fail:
    sub_080C31E0(entity, *(s32 *)(entity + 0x24));
    return;
main:
    *(u32 *)(state + 0x20) = (u32)&gTrackedSpriteMotionTable[(*(u16 **)(spawnParams + 4))[3]];
    ((struct TrackerFields *)(*(u8 **)(state + 0x1C)))->f1 = 7;
    ((struct TrackerFields *)(*(u8 **)(state + 0x1C)))->f2 = (u16)scratch;
    ((struct TrackerFields *)(*(u8 **)(state + 0x1C)))->f4 = (*(u16 **)(spawnParams + 4))[0];
    ((struct TrackerFields *)(*(u8 **)(state + 0x1C)))->f6 = (*(u16 **)(spawnParams + 4))[1] + 1;
    ((struct TrackerFields *)(*(u8 **)(state + 0x1C)))->f8 = 0x10;
    ((struct TrackerFields *)(*(u8 **)(state + 0x1C)))->fA = 0xA;
    ((struct TrackerFields *)(*(u8 * volatile *)(state + 0x1C)))->fC = (u32)entity;
    *(u16 *)(state + 0xC) = (u16)scratch;
    *(u16 *)(state + 0xE) = (u16)scratch;
    *(u32 *)(state + 0x10) = *(u32 *)(state + 8);
    *(u32 *)(state + 0x14) = *(u32 *)(state + 8);
    do { do { do { do { sub_0801131C(spriteObj, animTarget, (void *)(gTrackedSpriteInitTable + (*(s32 *)state) * 3 * 4)); } while (0); } while (0); } while (0); } while (0);
    *(u32 *)(entity + 0x9C) = (u32)sub_08092374 + 1;
    *(u16 *)(entity + 2) |= 0x1000;
    scratch = *(s16 *)(entity + 0x22);
    *(u8 *)(entity + 0x19 + scratch * 2) = 0;
    scratch = *(s16 *)(entity + 0x22);
    stepPtr = entity + 0x18;
    do { do { do { startScriptStep(stepPtr, entity + 0x22); } while (0); } while (0); } while (0);
    scratch = *(s16 *)(entity + 0x22);
    *(u8 *)(entity + 0x19 + scratch * 2) += 1;
    do { do { do { sub_080C31E0(entity, *(u32 *)(*(u32 *)(entity + 0x14) + (stepPtr[((*(s16 *)(entity + 0x22)) << 1)]) * 4)); } while (0); } while (0); } while (0);
}
