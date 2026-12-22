extern void stepAnimationTrack(void *, void *);
extern void _call_via_r1(void *, void *);

extern u8 gCameraState[];
extern u8 gMainWorkspace[];

/* Steps the entity's animation track, then syncs its sprite to the screen:
 * the sprite's x/y become its world position minus the camera scroll (the
 * camera state holds 0x40-byte scroll entries, x at +0x1278, y at +0x127C),
 * rounded down to whole pixels. Releases the entity when the track ends.
 * Same body as syncSpriteToCameraScroll, used by another entity type. */
void syncSpriteToCameraScrollAlt(void *entity)
{
    u8 *animTrack;
    u8 *camera;
    void *sprite;
    u8 *scrollData;

    sprite = *(void **)((u8 *)entity + 0x38);
    animTrack = *(u8 **)((u8 *)entity + 0x3C);
    stepAnimationTrack(sprite, animTrack);

    if (*animTrack & 2)
    {
        _call_via_r1(entity, *(void **)((u8 *)entity + 0x24));
        return;
    }

    camera = gCameraState;
    scrollData = gMainWorkspace;
    scrollData += 0x18A8;

    {
        u32 tableOffset;
        u8 *xTable;
        u8 *yTable;

        tableOffset = ((u32)*scrollData + 1) * 0x40;
        xTable = camera + 0x1278;
        *(u32 *)((u8 *)sprite + 0x14) = *(u32 *)((u8 *)entity + 0x4C) - ((*(u32 *)(xTable + tableOffset) + 0x8000) & 0xFFFF0000);

        tableOffset = ((u32)*scrollData + 1) * 0x40;
        yTable = camera + 0x127C;
        *(u32 *)((u8 *)sprite + 0x18) = *(u32 *)((u8 *)entity + 0x5C) - ((*(u32 *)(yTable + tableOffset) + 0xFFFF8000) & 0xFFFF0000);
    }
}
