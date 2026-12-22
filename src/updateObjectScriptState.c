struct FlagsAt0 { u16 flags; };
s32 updateObjectDisplayState(void *, void *);
void syncSpriteToWorldPosition(void *, void *);
void sub_080C31E0(void *, void *);

/**
 * Validates the owner bounds/flags and may tear down via a script callback; if the display state is
 * not active, advances the script command sequence through a command table, then syncs the sprite to
 * world position.
 */
void updateObjectScriptState(u8 *self) {
    u8 *targetObj = *(u8 **)(self + 0x38);
    u8 *ownerObj = *(u8 **)(self + 0x3C);

    if ((u32)(*(u32 *)(ownerObj + 8) + 0x001FFFFF) > 0x023FFFFEu ||
        *(s32 *)(ownerObj + 0xC) <= -0x200000 ||
        *(s32 *)(ownerObj + 0xC) > 0x021FFFFF) {
        goto teardown;
    }

    if (*(u16 *)(*(u8 **)(ownerObj + 0x28) + 0x14) & 1) {
        ((struct FlagsAt0 *)ownerObj)->flags |= 1;
    }
    if (*(u16 *)ownerObj & 1) {
teardown:
        sub_080C31E0(self, *(void **)(self + 0x24));
        return;
    }

    if (updateObjectDisplayState(targetObj, ownerObj) == 0) {
        s32 scriptOffset;
        u8 *scriptCmdArray;
        u8 cmdByte;
        *(u32 *)(self + 0x14) = 0x0866FF0C;
        *(u16 *)(self + 0x22) = *(u16 *)(self + 0x22) + 1;
        scriptOffset = *(s16 *)(self + 0x22) * 2;
        *(u8 *)((u32)scriptOffset + (u32)self + 0x19) = *(u8 *)((u32)scriptOffset + (u32)self + 0x19) + 1;
        scriptOffset = *(s16 *)(self + 0x22) * 2;
        scriptCmdArray = self + 0x18;
        scriptCmdArray += scriptOffset;
        cmdByte = *scriptCmdArray;
        sub_080C31E0(self, *(void **)(cmdByte * 4 + *(u32 *)(self + 0x14)));
        *(u16 *)(self + 0x22) = *(u16 *)(self + 0x22) - 1;
    }
    syncSpriteToWorldPosition(self, targetObj);
}
