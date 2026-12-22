extern s32 divideInt(s32, s32);
extern s32 moduloInt(s32, s32);

/* Write the decimal digits of a value right-aligned into a u16 tile map of
 * digitCount tiles. Each digit is (tileBase + digit) & 0x3FF with the palette
 * in the high bits; leading zeros past the first written digit are blanked. */
/**
 * Writes the decimal digits of a value right-aligned into a u16 tile map of digitCount tiles. Each
 * digit is drawn as (tileBase + digit) & 0x3FF with the palette in the high bits, and leading zeros
 * past the first written digit are blanked.
 */
void drawNumberTiles(s32 initialValue, s32 paletteIndex, s32 digitCount, s32 tileOffset, u16 *dest)
{
  s32 value;
  s32 remaining;
  u16 *cursor;
  u8 palette;
  u16 tileBase;
  s32 hasWritten;
  value = initialValue;
  remaining = digitCount;
  cursor = dest;
  palette = paletteIndex;
  tileBase = tileOffset;
  hasWritten = 0;
  while (remaining != 0)
  {
    s32 digit;
    digit = moduloInt(value, 10);
    value = divideInt(value, 10);
 do { if (((hasWritten == 0) || (value != 0)) || (digit != 0)) { *cursor = ((tileBase + digit) & 0x3FF) | (palette << 12); } else { *cursor = (u16) digit; } cursor--; remaining--; hasWritten = 1; } while (0);
  }
}
