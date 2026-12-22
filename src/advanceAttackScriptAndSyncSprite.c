s32 updateObjectDisplayState(void *, void *);
void syncSpriteToWorldPosition(void *, void *);
void sub_080C31E0(void *, void *);

/**
 * Per-frame update for a view-bound object that runs the attack command table: when its world position
 * leaves the view bounds, run its cleanup callback and return. Otherwise refresh its display state
 * and, if that is not handled, execute the current attack-script command with the script index
 * temporarily advanced so the handler sees the next command; finally sync the sprite to the object's
 * world position.
 */
void advanceAttackScriptAndSyncSprite(void *self) {
    u8 *sprite = *(u8 **)((u8 *)self + 0x38);
    u8 *work = *(u8 **)((u8 *)self + 0x3C);
    s32 cmdOffset;
    u8 *cmdPtr;
    u8 cmdIndex;

    if ((u32)(*(s32 *)(work + 8) + 0x001FFFFF) > 0x023FFFFEu ||
        *(s32 *)(work + 0xc) <= (s32)0xFFE00000 ||
        *(s32 *)(work + 0xc) > 0x021FFFFF) {
        sub_080C31E0(self, *(void **)((u8 *)self + 0x24));
        return;
    }
    if (updateObjectDisplayState(sprite, work) == 0) {
        *(u32 *)((u8 *)self + 0x14) = 0x08670464;
        *(u16 *)((u8 *)self + 0x22) = *(u16 *)((u8 *)self + 0x22) + 1;
        cmdOffset = *(s16 *)((u8 *)self + 0x22) * 2;
        *(u8 *)((u32)cmdOffset + (u32)self + 0x19) = *(u8 *)((u32)cmdOffset + (u32)self + 0x19) + 1;
        cmdOffset = *(s16 *)((u8 *)self + 0x22) * 2;
        cmdPtr = self;
        cmdPtr += 0x18;
        cmdPtr += cmdOffset;
        cmdIndex = *(u8 *)cmdPtr;
        sub_080C31E0(self, *(void **)(cmdIndex * 4 + *(u32 *)((u8 *)self + 0x14)));
        *(u16 *)((u8 *)self + 0x22) = *(u16 *)((u8 *)self + 0x22) - 1;
    }
    syncSpriteToWorldPosition(self, sprite);
}
