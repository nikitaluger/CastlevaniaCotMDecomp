s32 updateObjectDisplayState(void *, void *);
void syncSpriteToWorldPosition(void *, void *);
void sub_080C31E0(void *, void *);

/**
 * Dispatches the next attack script command for an entity when active: despawns it via its cleanup
 * handler if the state position is outside the world bounds, otherwise updates display state and, when
 * ready, advances the script cursor and calls the next command handler from the attack script table;
 * then syncs the sprite to the state position.
 */
void updateAttackScriptStep(u8 *self) {
    u8 *sprite = *(u8 **)(self + 0x38);
    u8 *state = *(u8 **)(self + 0x3C);

    if ((u32)(*(u32 *)(state + 8) + 0x001FFFFF) > 0x023FFFFEu ||
        *(s32 *)(state + 0xC) <= -0x200000 ||
        *(s32 *)(state + 0xC) > 0x021FFFFF) {
        sub_080C31E0(self, *(void **)(self + 0x24));
        return;
    }

    if (updateObjectDisplayState(sprite, state) == 0) {
        s32 scriptOffset;
        u8 *scriptEntry;
        u8 command;
        *(u32 *)(self + 0x14) = (u32)0x08670480;
        *(u16 *)(self + 0x22) = *(u16 *)(self + 0x22) + 1;
        scriptOffset = *(s16 *)(self + 0x22) * 2;
        *(u8 *)((u32)scriptOffset + (u32)self + 0x19) = *(u8 *)((u32)scriptOffset + (u32)self + 0x19) + 1;
        scriptOffset = *(s16 *)(self + 0x22) * 2;
        scriptEntry = self + 0x18;
        scriptEntry += scriptOffset;
        command = *scriptEntry;
        sub_080C31E0(self, *(void **)(command * 4 + *(u32 *)(self + 0x14)));
        *(u16 *)(self + 0x22) = *(u16 *)(self + 0x22) - 1;
    }
    syncSpriteToWorldPosition(self, sprite);
}
