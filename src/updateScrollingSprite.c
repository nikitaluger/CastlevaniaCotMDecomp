extern void sub_080C31E0(void *, void *);

struct S_02025FF0_18A8 { u8 _0[0x18A8]; u8 cameraIndex; };
extern struct S_02025FF0_18A8 gMainWorkspace;
extern u8 gCameraState[];
extern u16 D_080F3E30[];

/* Update a sprite's screen position from camera scroll, decrement its lifetime timer, and on expiry call the cleanup helper; otherwise refresh its scale from a fade table. */ void updateScrollingSprite(u8 *entity)
{
    u8 *sprite;
    u8 *table;
    u32 index;
    u8 *xBase;
    u8 *yBase;
    s32 scrollX;
    s32 scrollY;
    s8 timer;
    u16 value;

    sprite = *(u8 **)(entity + 0x38);
    *(u32 *)(entity + 0x5c) -= 0x8000;
    table = gCameraState;
    index = (gMainWorkspace.cameraIndex + 1) * 0x40;
    xBase = table + 0x1278;
    scrollX = *(u32 *)(xBase + index);
    *(u32 *)(sprite + 0x14) = *(u32 *)(entity + 0x4c) - ((scrollX + 0x8000) & 0xFFFF0000);
    index = (gMainWorkspace.cameraIndex + 1) * 0x40;
    yBase = table + 0x127C;
    scrollY = *(u32 *)(yBase + index);
    *(u32 *)(sprite + 0x18) = *(u32 *)(entity + 0x5c) - ((scrollY + 0xFFFF8000) & 0xFFFF0000);
    *(u8 *)(entity + 0x70) = *(u8 *)(entity + 0x70) - 1;
    if (*(u8 *)(entity + 0x70) == 0) {
        sub_080C31E0(entity, *(u32 *)(entity + 0x24));
        return;
    }
    value = D_080F3E30[*(u8 *)(entity + 0x70) - 1];
    *(u16 *)(sprite + 4) = value;
    *(u16 *)(sprite + 6) = value;
}
