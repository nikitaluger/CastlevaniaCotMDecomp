extern u16 gMenuGfxRecordIndex[];
extern u8 gMenuGfxRecords[];
extern union {
    u8 b[0x800];
    s8 sb[0x800];
} gMenuState;
inline u16 inline_fn(u32 base, int index)
{
  return *((u16 *) (base + index));
}

/* Pick an 8-byte graphics record for the actor's sprite out of the gMenuGfxRecordIndex
 * table, then set or clear the sprite's highlight bit (0x40) according to a
 * comparison of two runtime state values. */
/**
 * Looks up the 8-byte graphics record for the actor's sprite type in gMenuGfxRecordIndex and points
 * the sprite's record field at it. Then it sets the sprite's highlight bit (0x40) when the current
 * menu animation frame has advanced more than 8 past its counter, and clears it otherwise.
 */
void updateMenuPreviewSprite(u8 *actor)
{
  u32 gfxTable;
  u8 *typePtr;
  s8 typeIndex;
  u32 gfxOff;
  s8 typeIndex2;
  u8 stateVal;
  s8 stateSigned;
  s8 stateIndex;
  s32 diff;
  u8 *flagPtr;
  u8 flags;
  u32 sprite;

  sprite = *((u32 *) (actor + 0x38));
  gfxTable = (u32) gMenuGfxRecordIndex;
  typePtr = actor + 0x44;
  typeIndex = ((s8 *) typePtr)[0];
  gfxOff = ((u32) inline_fn(gfxTable, ((u32) typeIndex) * 2)) << 3;
  *((u32 *) (sprite + 0x24)) = (u32) (gMenuGfxRecords + gfxOff);
  typeIndex2 = (s8) typePtr[0];
  if (typeIndex2 == 0)
  {
    stateIndex = (s8) gMenuState.b[0x6A];
    stateSigned = ((s8 *) ((gMenuState.b + 0x6F) + stateIndex))[0];
    if (stateSigned > 0)
    {
      flagPtr = (u8 *) (sprite + 0x2A);
      flags = (*flagPtr) | 0x40;
      *flagPtr = flags;
      return;
    }
  }
  else
  {
    stateIndex = gMenuState.sb[0x6A];
    stateVal = *(u8 *) (gMenuState.b + 0x6A + 0x89 + stateIndex);
    stateSigned = ((s8 *) ((gMenuState.b + 0x6F) + stateIndex))[0];
    diff = stateVal - stateSigned;
    if (diff > 8)
    {
      flagPtr = (u8 *) (sprite + 0x2A);
      flags = (*flagPtr) | 0x40;
      *flagPtr = flags;
      return;
    }
  }
  flagPtr = (u8 *) (sprite + 0x2A);
  flags = (*flagPtr) & 0xBF;
  *flagPtr = flags;
}
