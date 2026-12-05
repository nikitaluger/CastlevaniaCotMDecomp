s32 updateObjectDisplayState(void *, void *);
void syncSpriteToWorldPosition(void *, void *);
void sub_080C31E0(void *, void *);
extern u16 gCrossfadeGfxState[];
/* Check the owner is still in bounds; if not, tear down and return.
 * Otherwise set the crossfade graphics state, advance the object's
 * display state, and on completion bump the script step and dispatch
 * the next handler before syncing the sprite to the world position. */
void updateCrossfadeObjectStep(u8 *self) {
    u8 *target = *(u8 **)(self + 0x38);
    u8 *owner = *(u8 **)(self + 0x3C);

    if ((u32)(*(u32 *)(owner + 8) + 0x001FFFFF) > 0x023FFFFEu ||
        *(s32 *)(owner + 0xC) <= -0x200000 ||
        *(s32 *)(owner + 0xC) > 0x00BFFFFF) {
        sub_080C31E0(self, *(void **)(self + 0x24));
        return;
    }

    gCrossfadeGfxState[2] = 0x3F40;
    gCrossfadeGfxState[3] = 0x060A;

    if (updateObjectDisplayState(target, owner) == 0) {
        s32 scriptOff;
        u8 *cmdArray;
        u8 cmdByte;
        *(u32 *)(self + 0x14) = (u32)0x086701D4;
        *(u16 *)(self + 0x22) = *(u16 *)(self + 0x22) + 1;
        scriptOff = *(s16 *)(self + 0x22) * 2;
        *(u8 *)((u32)scriptOff + (u32)self + 0x19) = *(u8 *)((u32)scriptOff + (u32)self + 0x19) + 1;
        scriptOff = *(s16 *)(self + 0x22) * 2;
        cmdArray = self + 0x18;
        cmdArray += scriptOff;
        cmdByte = *cmdArray;
        sub_080C31E0(self, *(void **)(cmdByte * 4 + *(u32 *)(self + 0x14)));
        *(u16 *)(self + 0x22) = *(u16 *)(self + 0x22) - 1;
    }
    syncSpriteToWorldPosition(self, target);
}
