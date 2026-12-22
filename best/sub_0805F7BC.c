typedef struct {
    u16 flags;
    u16 pad;
    void *obj;
} SpawnRec;

extern u8 gCameraState[];
extern u8 gMainWorkspace[];
extern SpawnRec gSpawnRecs[];
extern s32 gActiveObjectPoolHead;
extern u16 D_02027858;
extern s32 D_02027870;
extern void *sub_0805FA88(s32 parent, s32 type);
extern void *spawnObject(s32 parent, s32 type);
extern void sub_0805FB88(void *);
extern void sub_0805FB5C(void *);

void sub_0805F7BC(void *arg0)
{
    s32 *__base_gActiveObjectId;
    u8 *__base_gCameraState;
    void *p;
    s32 off, rawX, x, rawY, y;
    s32 xMin, xMax, yMin, yMax;
    s32 i, byteOff;
    SpawnRec *rec;
    u16 flags, v2, v;
    void *newObj;
    void *newObj_gc;
    void (*cb)(void *);
    s16 wx;
    int temp;

    do { do { do { p = *(void **)((u8 *)arg0 + 0x3C);
    off = (gMainWorkspace[0x18A8] + 1) << 6;
    do { temp = 0x1278 + off; } while (0);
    __base_gCameraState = gCameraState;
    rawX = *(s32 *)(__base_gCameraState + temp);
    do { do { do { if (rawX < 0) rawX -= 1;
    x = rawX >> 16;
    rawY = *(s32 *)(gCameraState + 0x127C + off);
    if (rawY < 0) rawY -= 1;
    y = rawY >> 16;
    xMin = x - 0x40; } while (0);
    xMax = x + 0x130; } while (0); } while (0); } while (0); } while (0);
    rec = gSpawnRecs;
    yMin = y - 0x40;
    yMax = y + 0x120;
    i = 0;
    byteOff = 0; } while (0);
    while (i < *(s16 *)((u8 *)p + 4))
    {
        flags = rec->flags;
        if (flags & 1) goto next;
        wx = *(s16 *)((u8 *)rec->obj);
        if (wx < xMin || wx > xMax || (*(s16 *)(((u8 *)rec->obj) + 2)) < yMin || (*(s16 *)(((u8 *)rec->obj) + 2)) > yMax) {
            *(u16 *)((u8 *)gSpawnRecs + byteOff) |= 8;
            goto next;
        }
        if (!(flags & 8)) goto next;
        v2 = *(u16 *)(((u8 *)rec->obj) + 0xA);
        if ((v2 & 0x4000) && (flags & 6)) goto next;
        if (flags) goto next;
        v = *(u16 *)(((u8 *)rec->obj) + 4);
        if ((u16)(v - 490) <= 22) {
            newObj = sub_0805FA88(D_02027858, v);
            cb = sub_0805FB88;
        } else if (flags >= (u16)(v - 134)) {
            if ((u16)(v - 372) <= 105) {
                newObj = sub_0805FA88((*__base_gActiveObjectId), v);
                cb = sub_0805FB88;
            } else {
                __base_gActiveObjectId = &gActiveObjectPoolHead;
                { s32 *__fence___base_gActiveObjectId; do { __fence___base_gActiveObjectId = __base_gActiveObjectId; } while (0); newObj = spawnObject((*__fence___base_gActiveObjectId), v); }
                cb = sub_0805FB5C;
            }
        } else {
                   if ((u16)(v - 482) <= 7) {
            newObj = sub_0805FA88(D_02027870, v);
            cb = sub_0805FB88;
        } else goto next;
               }
        newObj_gc = newObj; if (newObj != NULL) {
            newObj = NULL;
            *(void **)((u8 *)newObj_gc + 0xAC) = rec;
            *(void **)((u8 *)newObj_gc + 0x24) = cb;
            rec->flags |= 1;
        }
    next:
        rec++;
        byteOff += 8;
        i++;
    }
}
