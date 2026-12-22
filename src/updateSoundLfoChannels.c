extern s32 _call_via_r1(s32, s32);
extern s32 gTrigFuncTable[];

struct Owner
{
  u8 _0[0x3C];
  u8 *object;
};

struct SoundState
{
  u8 _0[0x20];
  s32 baseLevel[2];
  u8 _1[0x48 - 0x28];
  s32 output;
  u8 _2[0x58 - 0x4C];
  s32 amplitude[2];
  s32 phase[2];
  s32 phaseStep[2];
  s32 phase2[2];
  s32 phaseStep2[2];
};

/**
 * Advances the low-frequency oscillator phase of both sound channels of a sound
 * object and refreshes their output levels and amplitudes using the game's trig
 * lookup table.
 */
void updateSoundLfoChannels(void *objectOwner)
{
  struct Owner *owner = objectOwner;
  u8 *soundObject = owner->object;
  u8 *outputSlot;
  u8 *state = soundObject + 0x48;
  u32 channel = 0;
  s32 *trigTable = gTrigFuncTable;
  u32 outputOffset = 0;
  do
  {
    ((struct SoundState *) state)->phase[channel] += ((struct SoundState *) state)->phaseStep[channel];
    *((s32 *) ((outputSlot = (u8 *) (&((struct SoundState *) state)->output)) + outputOffset)) = ((struct SoundState *) state)->baseLevel[channel] + _call_via_r1(((struct SoundState *) state)->phase[channel], *trigTable);
    ((struct SoundState *) state)->phase2[channel] += ((struct SoundState *) state)->phaseStep2[channel];
    ((struct SoundState *) state)->amplitude[channel] = (_call_via_r1(((struct SoundState *) state)->phase2[channel], *trigTable) >> 6) + (0xC0 << 6);
    outputOffset += 0xC;
    channel++;
  }
  while (channel <= 1);
}
