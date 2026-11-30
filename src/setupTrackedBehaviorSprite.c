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

/* Spawns a tracked-behavior sprite: allocates its sprite object, work state and
 * motion tracker, positions it with camera-relative coordinates, initializes
 * the tracker and script fields from the spawn data, then dispatches the
 * entity's first script command. */
void setupTrackedBehaviorSprite(u8 *entity)
{
    u8 *spawnData;
    u8 *sprite;
    u8 *workState;
    struct WorkState *trackerState;
    u8 *tracker;
    s16 *params;
    u32 idx;
    u32 xAdj;
    u32 yAdj;
    s32 behaviorCheck;
    short zero;
    u32 statusIndex;
    u8 command;
    s32 slot_w1;
    s32 slot_w2;
    s32 *advanceFn;
    u8 *mainWorkspace;
    u8 *scriptPtr;

    spawnData = *(u8 **)(entity + 0xAC);
    sprite = allocSpriteObject();
    if (sprite == 0)
        {
          sub_080C31E0((s32)entity, *(u32 *)(entity + 0x24));
        goto done;
        }
    *(u32 *)(entity + 0x38) = (u32)sprite;
    allocWorkSlot(entity, 0, 0x44, 0);
    workState = *(u8 **)(entity + 0x3C);
    if (workState == 0)
        {
          sub_080C31E0((s32)entity, *(u32 *)(entity + 0x24));
        goto done;
        }
    *(u32 *)(workState + 0x24) = *(u32 *)(entity + 0x24);
    *(u32 *)(entity + 0x24) = (u32)sub_08094B44;
    params = *(s16 **)(spawnData + 4);
    *(u32 *)(workState + 8) = (u32)((s32)params[0] << 16);
    *(u32 *)(workState + 0xC) = (u32)((s32)params[1] << 16);
    mainWorkspace = gMainWorkspace;
    {
        u8 *spriteFlagsPtr;
        spriteFlagsPtr = mainWorkspace;
        spriteFlagsPtr += 0x18C2;
        {
            u16 flags = *(u16 *)sprite;
            flags |= *(u16 *)spriteFlagsPtr;
            zero = 0;
            *(u16 *)sprite = flags;
        }
    }
    *(u32 *)(sprite + 0x1C) = 0x8000000C;
    {
        u8 *roomIndexPtr;
        u8 *cameraTable;
        u8 *cameraXPtr;
        u32 cameraIdx;
        u32 xAdj;
        u32 yAdj;
        s32 screenY;

        cameraTable = gCameraState;
        roomIndexPtr = mainWorkspace;
        roomIndexPtr += 0x18A8;
        cameraIdx = ((u32)*roomIndexPtr + 1) * 0x40;
        cameraXPtr = cameraTable + 0x1278;
        xAdj = *(u32 *)(cameraXPtr + cameraIdx);
        *(u32 *)(sprite + 0x14) = *(u32 *)(workState + 8) - ((xAdj + 0x8000) & 0xFFFF0000);
        cameraIdx = ((u32)*roomIndexPtr + 1) * 0x40;
        cameraTable += 0x127C;
        yAdj = *(u32 *)(cameraTable + cameraIdx);
        *(u32 *)(sprite + 0x18) = *(u32 *)(workState + 0xC) - ((yAdj + 0xFFFF8000) & 0xFFFF0000);
        screenY = *(u32 *)(sprite + 0x18);
        trackerState = (struct WorkState *)(workState + 0x34);
        behaviorCheck = sub_08094B84(screenY);
        *(u32 *)(workState + 0x34) = (u32)behaviorCheck;
        if (behaviorCheck < 0)
            {
              sub_080C31E0((s32)entity, *(u32 *)(entity + 0x24));
            goto done;
            }
    }
    tracker = sub_08015914();
    trackerState->tracker = (struct TrackerFields *)tracker;
    if (tracker == 0)
        {
          sub_080C31E0((s32)entity, *(u32 *)(entity + 0x24));
        goto done;
        }
    goto main;
main:
    trackerState->tracker->f1 = 7;
    trackerState->tracker->f2 = (u16)zero;
    trackerState->tracker->f4 = *(u16 *)(*(s16 **)(spawnData + 4));
    trackerState->tracker->f6 = *(u16 *)(*(u16 **)(spawnData + 4) + 1) + 1;
    trackerState->tracker->f8 = 0x10;
    trackerState->tracker->fA = 8;
    trackerState->tracker->fC = (u32)entity;
    trackerState->field8 = 0;
    *(u16 *)(workState + 4) = 0x10;
    do { {
        u32 *handlerTable = D_0866FA78;
        u8 *frameTable;
        statusIndex = (u32)trackerState->status;
        *(u32 *)(sprite + 0x24) = handlerTable[statusIndex];
        frameTable = D_08100860;
        *(u16 *)(sprite + 0x28) = *(u16 *)(frameTable + statusIndex * 10);
    } } while (0);
    *(u32 *)(entity + 0x9C) = (u32)sub_08094B65;
    *(u16 *)(entity + 2) |= 0x1000;
    zero = *(s16 *)(entity + 0x22);
    *(u8 *)(entity + 0x19 + zero * 2) = 0;
    advanceFn = (s32 *)0x08671BB0;
    scriptPtr = entity + 0x18;
    sub_080C31E4(scriptPtr, entity + 0x22, *advanceFn);
    ++*(u8 *)(entity + *(s16 *)(entity + 0x22) * 2 + 0x19);
    scriptPtr += *(s16 *)(entity + 0x22) * 2;
    sub_080C31E0((s32)entity, *(u32 *)(*(u32 *)(entity + 0x14) + *scriptPtr * 4));
done:
    return;
}
