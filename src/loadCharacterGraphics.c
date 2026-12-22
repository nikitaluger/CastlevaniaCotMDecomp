/*
 * Load character `arg0`'s object tiles and palette, or blank the object tile
 * area when the character's graphic slot is empty.
 */
extern s32 getCharacterGraphicFlag(s8 charId);  /* non-zero when the character has a graphic */
extern void postDisplaySprite(s32, const void *, void *, s32, s32);
extern void postVramFill(s32, s32, void *, s32, s32);
extern const void *gCharacterTileGfx[];  /* object tile graphics per character */
extern const void *gCharacterPalettes[];  /* palette per character */

/**
 * Uploads character `characterId`'s object tiles and palette to the object VRAM and palette areas.
 * When the character has no graphic, it blanks the object tile area instead.
 */
void loadCharacterGraphics(u8 characterId)
{
    u32 idx;
    if (getCharacterGraphicFlag((s8)characterId) != 0) {
        idx = characterId;
        postDisplaySprite(1, gCharacterTileGfx[idx], (void *)0x06001000, 0x600, 0x10);
        postDisplaySprite(1, gCharacterPalettes[idx], (void *)0x05000080, 0x20, 0x10);
    } else {
        postVramFill(1, 0, (void *)0x06001000, 0x600, 0x10);
    }
}
