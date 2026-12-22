s32 isOutsideCameraBounds(s32, s32);
void stepAnimationTrack(void *, void *);
struct S_02025FF0_18A8
{
    u8 _0[0x18A8];
    u8 camIndex;
};
extern struct S_02025FF0_18A8 gMainWorkspace;
extern u8 gCameraState[];

/**
 * Update an entity's sprite view: set or clear the on-screen flag bit depending on whether the entity's
 * position lies inside the camera-bounded rectangle, step the view's animation track, then convert the
 * entity's world position to screen coordinates by subtracting the camera scroll.
 */
void updateActorSpriteView(void *entity)
{
    void *sprite;
    int newFlags;
    void *motion;
    void *animTrack;
    u8 *flags;

    sprite = *(void **)((u8 *)entity + 0x38);
    motion = *(void **)((u8 *)entity + 0x3C);
    animTrack = (u8 *)motion + 0x14;
    if (isOutsideCameraBounds(*(s32 *)((u8 *)motion + 0x0C), *(s32 *)((u8 *)motion + 0x10)) == 1)
    {
        flags = (u8 *)sprite + 0x2A;
        *flags = 0xBF & (*flags);
    }
    else
    {
        flags = (u8 *)sprite + 0x2A;
        newFlags = 0x40 | (*flags);
        *flags = newFlags;
    }
    stepAnimationTrack(sprite, animTrack);
    {
        u8 *cameraState = gCameraState;
        u32 cameraOffset = (gMainWorkspace.camIndex + 1) * 0x40;
        u8 *xScroll = cameraState + 0x1278;
        *(s32 *)((u8 *)sprite + 0x14) = (*(s32 *)((u8 *)motion + 0x0C)) - ((*(s32 *)(xScroll + cameraOffset) + 0x8000) & 0xFFFF0000);
    }
    {
        u8 *cameraState = gCameraState;
        u32 cameraOffset = (gMainWorkspace.camIndex + 1) * 0x40;
        u8 *yScroll = cameraState + 0x127C;
        *(s32 *)((u8 *)sprite + 0x18) = (*(s32 *)((u8 *)motion + 0x10)) - ((*(s32 *)(yScroll + cameraOffset) + 0xFFFF8000) & 0xFFFF0000);
    }
}
