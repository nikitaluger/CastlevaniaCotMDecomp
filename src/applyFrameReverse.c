struct AnimFrameRecord { u16 value; u16 duration; };
struct AnimFrameState { u8 mode; u8 recordIndex; u16 value; u32 valueFixed; };
struct AnimFrameOwner { u8 pad[0x28]; u16 timer; };

/* Load the last record of the current frame for reverse playback: walk from
 * the frame's first record to the next frame boundary (value bit 0x8000), then
 * apply the record just before it to the animation descriptor and copy its
 * duration to the owner. An empty frame leaves a zero value and marks the
 * descriptor as finished. */
void applyFrameReverse(struct AnimFrameOwner *owner, struct AnimFrameState *state, u16 *frameRecord, u32 mode)
{
  s32 index; u16 *scan; u16 *lastRecord; u16 highBit; u8 modeByte; u8 modeTrunc; u32 highBitInit;
  do { scan = frameRecord; } while (0);
  modeTrunc = (u8) mode; modeByte = modeTrunc; index = 0;
  if ((frameRecord[0] & 0x8000) == 0)
  {
    highBitInit = 0x8000; highBit = highBitInit; scan = frameRecord;
    do { scan += 2; index++; } while ((highBit & *(volatile u16 *)scan) == 0);
  }
  if (index > 0)
  {
    index--;
    lastRecord = frameRecord + (index * 2);
    state->value = lastRecord[0];
    state->valueFixed = (u32) state->value;
    state->valueFixed = state->valueFixed << 16;
    state->recordIndex = (index > 0) ? (index - 1) : (index + 1);
    state->mode = modeByte;
    owner->timer = lastRecord[1];
  }
  else
  {
    state->value = 0;
    state->valueFixed = 0;
    state->recordIndex = 0;
    state->mode = modeByte | 2;
    owner->timer = 0;
  }
}
