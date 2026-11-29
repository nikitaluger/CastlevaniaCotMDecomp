typedef struct {
    u16 flags;
    u16 pad;
    void *obj;
} SpawnRec;

extern u8 gCameraState[];
extern u8 gMainWorkspace[];
extern SpawnRec gSpawnRecs[];
extern s32 gActiveObjectId;
extern s32 D_02027858;
extern s32 D_02027870;
extern void *sub_0805FA88(s32 parent, s32 type);
extern void *sub_0805FB24(s32 parent, s32 type);
extern void sub_0805FB88(void *);
extern void sub_0805FB5C(void *);

void sub_0805F7BC(void *arg0)
{
    u8 *__base_gCameraState;
    void *p;
    s32 off, rawX, x, rawY, y;
    s32 xMin, xMax, yMin, yMax;
    s32 i, byteOff;
    SpawnRec *rec;
    u16 flags, v2, v;
    void *newObj;
    void (*cb)(void *);
    s16 wx, wy;

    p = *(void **)((u8 *)arg0 + 0x3C);
    __base_gCameraState = gCameraState;
    off = (gMainWorkspace[0x18A8] + 1) << 6;
    rawX = *(s32 *)(__base_gCameraState + 0x1278 + off);
    if (rawX < 0) rawX -= 1;
    x = rawX >> 16;
    rawY = *(s32 *)(__base_gCameraState + 0x127C + off);
    if (rawY < 0) rawY -= 1;
    y = rawY >> 16;
    xMin = x - 0x40;
    xMax = x + 0x130;
    yMin = y - 0x40;
    yMax = y + 0x120;
    i = 0;
    byteOff = 0;
    rec = gSpawnRecs;
    while (i < *(s16 *)((u8 *)p + 4))
    {
        flags = rec->flags;
        if (flags & 1) goto next;
        wx = *(s16 *)((u8 *)rec->obj);
        wy = *(s16 *)(((u8 *)rec->obj) + 2);
        if (wx < xMin || wx > xMax || wy < yMin || wy > yMax) {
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
        } else if ((u16)(v - 134) <= flags) {
            if ((u16)(v - 372) > 105) {
                newObj = sub_0805FB24(gActiveObjectId, v);
                cb = sub_0805FB5C;
            } else {
                newObj = sub_0805FA88(gActiveObjectId, v);
                cb = sub_0805FB88;
            }
        } else if ((u16)(v - 482) <= 7) {
            newObj = sub_0805FA88(D_02027870, v);
            cb = sub_0805FB88;
        } else goto next;
        if (newObj != NULL) {
            *(void **)((u8 *)newObj + 0xAC) = rec;
            *(void **)((u8 *)newObj + 0x24) = cb;
            rec->flags |= 1;
        }
    next:
        rec++;
        byteOff += 8;
        i++;
    }
}
