/**
 * Updates a sound channel's left/right volume and pitch when its update flags are set, then clears
 * those flags.
 */
void UpdateChannelVolPitch(u32 unused0, u8 *channel, u32 unused2)
{
  u32 updateBit = 1;
  u32 volumeFlags = channel[0] & updateBit;
  u32 volumeScale;
  u32 modVolume;
  u32 panBase;
  s32 pan;
  u32 volume;
  u32 unused3;
  u32 volumeRight;
  u32 pitchMod;
  s32 pitchBase;
  s32 pitchSum1;
  s32 pitchShifted;
  s32 pitchSum2;
  s32 pitchSum3;
  s32 pitchFinal;
  u32 bendHi;
  u32 bendLo;
  u32 r0final;
  u32 volumeHi;
  u32 volumeLo;
  u32 unusedFlag;
  if (volumeFlags == 0)
  {
    goto part2;
  }
  volumeLo = channel[0x12];
  volumeHi = channel[0x13];
  volumeScale = ((u32) (volumeHi * volumeLo)) >> 5;
  if (channel[0x18] == 1)
  {
    modVolume = (u32) (((s32) ((s8) channel[0x16])) + 0x80);
    modVolume = modVolume * volumeScale;
    volumeScale = modVolume >> 7;
  }
  panBase = (u32) (((s8) channel[0x14]) * 2);
  pan = ((s32) panBase) + ((s32) ((s8) channel[0x15]));
  if (channel[0x18] == 2)
  {
    pan += (s32) ((s8) channel[0x16]);
  }
  if (pan < (-0x80))
  {
    pan = -0x80;
  }
  else
    if (pan > 0x7F)
  {
    pan = 0x7F;
  }
  volume = ((u32) (pan + 0x80)) * volumeScale;
  volume = volume >> 8;
  volume = (volume << 24) >> 24;
  if (volume > 0xFF)
  {
    volume = 0xFF;
  }
  channel[0x10] = (u8) volume;
  volume = ((u32) (0x7F - pan)) * volumeScale;
  volume = volume >> 8;
  volume = (volume << 24) >> 24;
  if (volume > 0xFF)
  {
    volume = 0xFF;
  }
  channel[0x11] = (u8) volume;
  part2:
  if (channel[0] & 4)
  {
    pitchMod = (u32) (((s32) ((s8) channel[0x0E])) * ((s32) channel[0x0F]));
    pitchBase = (s32) ((s8) channel[0x0C]);
    pitchSum1 = pitchBase + ((s32) pitchMod);
    pitchShifted = pitchSum1 << 2;
    bendHi = (u32) (((s32) ((s8) channel[0x0A])) << 8);
    pitchSum2 = pitchShifted + ((s32) bendHi);
    bendLo = (u32) (((s32) ((s8) channel[0x0B])) << 8);
    pitchSum3 = pitchSum2 + ((s32) bendLo);
    pitchFinal = pitchSum3 + ((s32) channel[0x0D]);
    if (channel[0x18] == 0)
    {
      pitchFinal += (s32) (((s32) ((s8) channel[0x16])) << 4);
    }
    channel[0x08] = (u8) (((s32) pitchFinal) >> 8);
    channel[0x09] = (u8) pitchFinal;
  }
  channel[0] = channel[0] & 0xFA;
}
