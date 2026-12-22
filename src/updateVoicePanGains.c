extern s32 sub_0809C4E8(s32, u8, s32, s32, s32);
extern s32 _call_via_r1(s32, s32);
extern s32 gTrigFuncTable[];

/* Derives a stereo-pan gain pair from a sound's phase (mirrored when the
 * sprite's flag bit 0x10 is clear) and stores it, with the sound type and
 * phase, into a voice object. */
void updateVoicePanGains(void *sound, s32 voice, u8 soundType)
{
  s32 panGain;
  s32 *trigFunc;
  u16 phase;
  if (sound != NULL)
  {
    phase = (*((u16 *) (((s8 *) sound) + 0x7C))) + 0x1000;
    if (!(0x10 & (*((u16 *) (((s8 *) (*((void **) (((s8 *) sound) + 0x38)))) + 2)))))
    {
      phase = 0x8000 - phase;
    }
    trigFunc = gTrigFuncTable;
    panGain = (*((s32 *) (((s8 *) sound) + 0x4C))) + ((_call_via_r1(phase + 0x4000, *trigFunc) >> 8) << 0xD);
    sub_0809C4E8(voice, soundType, panGain, (*((s32 *) (((s8 *) sound) + 0x5C))) + ((_call_via_r1((s32) phase, *trigFunc) >> 8) << 0xD), (s32) phase);
  }
}
