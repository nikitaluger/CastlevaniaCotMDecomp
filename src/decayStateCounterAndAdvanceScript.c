extern s32 refreshMotionTrail(void *, void *);
extern s32 sub_080C31E0(s32, s32);
extern void sub_080C31E8(void *, void *, s32, s32);
extern u32 gTrigFuncTable;
extern u32 gMenuScriptCallback;

/* Decay a state counter and scale two trig lookups by it to set the state's
 * motion components; when the counter reaches zero, advance the script step. */
/* Decay a state counter and scale two trig lookups by it to set the state's motion components; when the counter reaches zero, advance the script step. */ void decayStateCounterAndAdvanceScript(u8 *entity)
{
  u8 *state;
  u8 *work;
  u8 *counter;
  u8 *anglePtr;
  u32 *trigFunc;
  u32 *cmdParam;
  s32 count;
  state = *((u8 **) (entity + 0x3C));
  work = state + 0x48;
  counter = work + 0xEC;
  if ((--(*((s32 *) counter))) < 0)
  {
    *((s32 *) counter) = 0;
  }
  trigFunc = &gTrigFuncTable;
  anglePtr = state + 0x130;
  *((s32 *) (state + 0xFC)) = (sub_080C31E0((*((s32 *) (state + 0x130))) + 0x4000, *trigFunc) * (*((s32 *) counter))) >> 7;
  *((s32 *) (state + 0x100)) = (sub_080C31E0(*((s32 *) anglePtr), *trigFunc) * (*((s32 *) counter))) >> 7;
  refreshMotionTrail(entity, work);
  count = *((s32 *) counter);
  if (count == 0)
  {
    s16 scriptIdx = *((s16 *) (entity + 0x22));
    *((u8 *) ((entity + (scriptIdx * 2)) + 0x17)) = count;
    cmdParam = &gMenuScriptCallback;
    sub_080C31E8(entity + 0x18, entity + 0x22, 0, *cmdParam);
  }
}
