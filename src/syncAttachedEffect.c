void setObjectAnimation(void *, void *, s16, s32);
void syncSpriteToWorldPosition(void *, void *);

/* Attach an effect to its owner: set the flip flags from its own direction
 * fields, play its animation frame, copy the owner's position and update the
 * sprite. */
void syncAttachedEffect(void *effect) {
    u8 *sprite = *(u8 **)((u8 *)effect + 0x38);
    u8 *work = *(u8 **)((u8 *)effect + 0x3C);
    u8 *animation = work + 0x34;
    u8 *owner = *(u8 **)(*(u8 **)((u8 *)effect + 0x28) + 0x3C);

    if (*(u8 *)((u8 *)effect + 0x58) != 0) {
        u8 *flags = sprite + 0x2A;
        u8 tmp = 0xBF & *flags;
        *flags = tmp;
    } else {
        u8 *flags = sprite + 0x2A;
        u8 tmp = 0x40 | *flags;
        *flags = tmp;
    }

    if (*(s8 *)((u8 *)effect + 0x54) == -1) {
        u16 tmp = 0xFFEF & *(u16 *)(sprite + 2);
        *(u16 *)(sprite + 2) = tmp;
    } else {
        u16 tmp = 0x10 | *(u16 *)(sprite + 2);
        *(u16 *)(sprite + 2) = tmp;
    }

    setObjectAnimation(sprite, animation, *(s16 *)((u8 *)effect + 0x4C), 0);
    *(u32 *)(work + 8) = *(u32 *)(owner + 8);
    *(u32 *)(work + 0xC) = *(u32 *)(owner + 0xC);
    syncSpriteToWorldPosition(effect, sprite);
}
