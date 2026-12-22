extern void restoreSpriteAttrNibbleOffset(void *);
extern void updateWeaponPartLayout(void *, void *, void *, void *, void *);
extern s32 sub_080C31E0(s32, s32);
extern u8 gCameraState[];
extern u8 gMainWorkspace[];

/* Initializes a weapon entity's state: updates the owner's animation flags,
 * dispatches its slot callback, runs the sub-object setup, then copies the
 * camera-corrected world position back through the coordinate table. */
/* Advances a scripted weapon entity: updates owner sprite nibble, dispatches the current step handler, runs sub-object setup, restores nibble, and syncs owner position from camera-adjusted work coordinates. */ void updateScriptedWeaponEntity(u8 *self) {
    u8 *owner;
    u8 *work;
    u8 *stepSlot;
    u8 *workSub;
    u8 *workState;
    u32 scrollIndex;
    u32 camX;
    u32 camY;
    u8 *camera;
    u8 *frameCounter;
    u8 *scrollX;
    u8 *scrollY;
    u32 frameCounterOffset;

    owner = *(u8 **)(self + 0x38);
    work = *(u8 **)(self + 0x3C);
    workSub = work + 0x34;
    workState = work + 0x48;

    *(u16 *)(owner + 0x00) = (*(u16 *)(owner + 0x00) & 0x0FFF) | (((*(u16 *)(work + 0x22)) + 8) << 12);
    *(u32 *)(self + 0x14) = 0x0866FF8C;
    *(u16 *)(self + 0x22) = *(u16 *)(self + 0x22) + 1;
    stepSlot = (u8 *)((s32)(*(s16 *)(self + 0x22)) * 2 + (u32)self);
    *(u8 *)(stepSlot + 0x19) = *(u8 *)(stepSlot + 0x19) + 1;

    {
        s32 slotOff = *(s16 *)(self + 0x22) * 2;
        u8 *slots = self + 0x18;
        u8 slotByte = *(u8 *)((u32)slots + (u32)slotOff);
        sub_080C31E0((s32)self, *(u32 *)(*(u32 *)(self + 0x14) + slotByte * 4));
    }

    *(u16 *)(self + 0x22) = *(u16 *)(self + 0x22) - 1;
    updateWeaponPartLayout(self, owner, workSub, work, workState);
    restoreSpriteAttrNibbleOffset(owner);

    camera = gCameraState;
    frameCounterOffset = 0x18A8;
    frameCounter = gMainWorkspace + frameCounterOffset;
    scrollIndex = ((u32)*frameCounter + 1) * 0x40;
    scrollX = camera + 0x1278;
    camX = *(u32 *)(scrollX + scrollIndex);
    *(u32 *)(owner + 0x14) = *(u32 *)(work + 0x08) - ((camX + 0x8000) & 0xFFFF0000);

    scrollIndex = ((u32)*frameCounter + 1) * 0x40;
    scrollY = camera + 0x127C;
    camY = *(u32 *)(scrollY + scrollIndex);
    *(u32 *)(owner + 0x18) = *(u32 *)(work + 0x0C) - ((camY + 0xFFFF8000) & 0xFFFF0000);
}
