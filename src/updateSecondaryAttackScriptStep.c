s32 updateObjectDisplayState(void *, void *);
void syncSpriteToWorldPosition(void *, void *);
void sub_080C31E0(void *, void *);

/**
 * Dispatches the next attack script command for an entity when active: despawns it via its cleanup
 * handler if the state position is outside the world bounds, otherwise updates display state and, when
 * ready, advances the script cursor and calls the next command handler from the secondary attack
 * script table (0x086704A4); then syncs the sprite to the state position.
 */
void updateSecondaryAttackScriptStep(void *self) {
    u8 *sprite = *(u8 **)((u8 *)self + 0x38);
    u8 *state = *(u8 **)((u8 *)self + 0x3C);
    s32 scriptOffset;
    u8 *scriptEntry;
    u8 command;

    if ((u32)(*(s32 *)(state + 8) + 0x001FFFFF) > 0x023FFFFEu ||
        *(s32 *)(state + 0xc) <= (s32)0xFFE00000 ||
        *(s32 *)(state + 0xc) > 0x021FFFFF) {
        sub_080C31E0(self, *(void **)((u8 *)self + 0x24));
        return;
    }
    if (updateObjectDisplayState(sprite, state) == 0) {
        *(u32 *)((u8 *)self + 0x14) = 0x086704A4;
        *(u16 *)((u8 *)self + 0x22) = *(u16 *)((u8 *)self + 0x22) + 1;
        scriptOffset = *(s16 *)((u8 *)self + 0x22) * 2;
        *(u8 *)((u32)scriptOffset + (u32)self + 0x19) = *(u8 *)((u32)scriptOffset + (u32)self + 0x19) + 1;
        scriptOffset = *(s16 *)((u8 *)self + 0x22) * 2;
        scriptEntry = self;
        scriptEntry += 0x18;
        scriptEntry += scriptOffset;
        command = *(u8 *)scriptEntry;
        sub_080C31E0(self, *(void **)(command * 4 + *(u32 *)((u8 *)self + 0x14)));
        *(u16 *)((u8 *)self + 0x22) = *(u16 *)((u8 *)self + 0x22) - 1;
    }
    syncSpriteToWorldPosition(self, sprite);
}
