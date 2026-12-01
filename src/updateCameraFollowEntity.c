struct CameraFollowSceneState {
    u8 _0[0x10];
    u32 sceneFlags;
    u8 _1[0x14ED - 0x14];
    u8 counter;
    u8 _2[0x14FC - 0x14EE];
    u32 enableFlag;
    u8 _3[0x1728 - 0x1500];
    u32 primaryX;
    u32 primaryY;
    u8 _4[0x173A - 0x1730];
    u8 viewMode;
    u8 _5[0x174C - 0x173B];
    u32 secondaryX;
    u32 secondaryY;
    u8 _6[0x18C2 - 0x1754];
    u16 spriteAttrMask;
};
extern struct CameraFollowSceneState gMainWorkspace;

extern s32 applyAreaSpecialBehavior(void *, void *, void *);
extern void setSpriteScreenPosition(void *, void *);
extern s32 stepDelayTimer(void *, void *);
extern void _call_via_r1(void *, u32);

/* Updates a camera-followed entity: applies area special behavior, syncs its object
 * position from primary or secondary scene coordinates, refreshes the sprite, and
 * despawns when the delay timer expires or the scene state requests it. */
void updateCameraFollowEntity(void *arg0) {
    void *entity = arg0;
    u8 *object;
    u8 *objectData;
    u8 *sprite;
    u8 *objectDataSaved;

    object = *(u8 **)((u8 *)entity + 0x6C);
    objectData = object + 4;
    sprite = *(u8 **)((u8 *)entity + 0x38);
    objectDataSaved = objectData;
    if (applyAreaSpecialBehavior(entity, sprite, objectData) != 0) return;

    if (object[0x55] == 0x33) {
        u32 v = *(u16 *)(sprite + 2) & 0xFFEF;
        *(u16 *)(sprite + 2) = (u16)v;
        {
            u8 *p = *(u8 **)((u8 *)entity + 0x28);
            u8 *q = *(u8 **)(p + 0x38);
            *(u16 *)(sprite + 2) = (u16)((*(u16 *)(q + 2) & 0x10) | v);
        }
        *(u32 *)(object + 4) = gMainWorkspace.primaryX;
        *(u32 *)(objectData + 4) = gMainWorkspace.primaryY;
        if (gMainWorkspace.enableFlag == 0) {
            _call_via_r1(entity, *(u32 *)((u8 *)entity + 0x24));
            return;
        }
    } else {
        *(u32 *)(object + 4) = gMainWorkspace.secondaryX;
        *(u32 *)(objectData + 4) = gMainWorkspace.secondaryY;
    }
    setSpriteScreenPosition(sprite, objectDataSaved);
    *(u16 *)sprite = (u16)(gMainWorkspace.spriteAttrMask | *(u16 *)((u8 *)entity + 0x7C));
    if (stepDelayTimer(objectData + 0x1C, sprite) == 0) {
        _call_via_r1(entity, *(u32 *)((u8 *)entity + 0x24));
        return;
    }
    if (gMainWorkspace.viewMode == 0x1C ||
        (gMainWorkspace.counter == 0 && gMainWorkspace.sceneFlags != 0)) {
        _call_via_r1(entity, *(u32 *)((u8 *)entity + 0x24));
    }
}
