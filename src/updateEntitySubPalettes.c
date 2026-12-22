extern u16 gSubPaletteColors[];

/** Refresh the entity's three 4-colour sub-palettes (entries 3-6) from the fixed
 * BGR555 table gSubPaletteColors; sprite type 0xF selects the alternate set for
 * the entity palette. Runs every frame from the contact-enemy update. */
void updateEntitySubPalettes(void *entity, void *sprite)
{
  void *state;
  void *fxState;
  u16 *paletteSrc;
  u16 * volatile *fx2PalettePtr;
  u16 *fxPaletteSrc;
  u16 *fx2PaletteSrc;
  state = *((void **) (((u8 *) entity) + 0x3C));
  fxState = ((u8 *) state) + 0x48;
  paletteSrc = gSubPaletteColors;
 do { fxPaletteSrc = paletteSrc + 8; fx2PaletteSrc = paletteSrc + 12; } while (0);
  if ((*((u16 *) (((u8 *) sprite) + 0x28))) == 0xF)
  {
    paletteSrc = paletteSrc + 4;
  }
  (*((u16 * volatile *) (((u8 *) state) + 0x28)))[3] = paletteSrc[0];
  (*((u16 * volatile *) (((u8 *) state) + 0x28)))[4] = paletteSrc[1];
  (*((u16 * volatile *) (((u8 *) state) + 0x28)))[5] = paletteSrc[2];
  (*((u16 * volatile *) (((u8 *) state) + 0x28)))[6] = paletteSrc[3];
  (*((u16 * volatile *) (((u8 *) fxState) + 8)))[3] = fxPaletteSrc[0];
  (*((u16 * volatile *) (((u8 *) fxState) + 8)))[4] = fxPaletteSrc[1];
  (*((u16 * volatile *) (((u8 *) fxState) + 8)))[5] = fxPaletteSrc[2];
  (*((u16 * volatile *) (((u8 *) fxState) + 8)))[6] = fxPaletteSrc[3];
  fx2PalettePtr = (u16 * volatile *) (((u8 *) fxState) + 0xC);
  (*((u16 * volatile *) (((u8 *) fxState) + 0xC)))[3] = fx2PaletteSrc[0];
  (*((u16 * volatile *) (((u8 *) fxState) + 0xC)))[4] = fx2PaletteSrc[1];
  (*((u16 * volatile *) (((u8 *) fxState) + 0xC)))[5] = fx2PaletteSrc[2];
  (*fx2PalettePtr)[6] = fx2PaletteSrc[3];
}
