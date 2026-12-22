struct CameraTarget { struct CameraTarget *self; u16 x; u16 y; };
extern struct CameraTarget gVramFreeList;

/* Set the global view target from two world coordinates: convert each to
 * 32-pixel units (the fixed bias recenters the X origin), store them, and
 * point the node back at itself. */
void sub_080163EC(s32 worldX, u32 worldY) {
    gVramFreeList.x = (u16)((u32)(worldX + (s32)0xF9FF0000) >> 5);
    gVramFreeList.y = (u16)(worldY >> 5);
    gVramFreeList.self = &gVramFreeList;
}
