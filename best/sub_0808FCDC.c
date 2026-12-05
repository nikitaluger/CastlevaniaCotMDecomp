extern u8 *allocSpriteObject(void);
extern s32 allocWorkSlot(u8 *, s32, s32, s32);
extern s32 sub_080904AC(void);
extern s32 allocEffectPart(void);
extern void initSpriteGraphics(s32, s32, s32);
extern void sub_08090484(void *);
extern s32 _call_via_r1(s32, s32);
extern s32 startScriptStep(s32, s32, s32);
extern u8 gCameraState[];
extern u8 gMainWorkspace[];
extern u8 D_081003CC[];
extern u16 D_081003EC[];
extern s32 gScriptCmdCallbackTable;
inline static u32 *inline_fn(u8 *arg0)
{
  return (u32 *) (arg0 + 4);
}

void sub_0808FCDC(u8 *entity)
{
  int __repair_constant = 4;
  u8 *source;
  u8 *sprite;
  u8 *state;
  u8 *animTrack;
  s32 result;
  s32 effectResult;
  s32 __repair_phase_effectResult;
  u8 *scrollTable;
  u8 *flagPtr;
  u8 *frameCounterPtr;
  u8 *__repair_phase_frameCounterPtr;
  u32 scrollRow;
  u32 scrollX;
  u32 scrollYRaw;
  s32 slot_1;
  s32 slot_2;
  long long slot_3;
  u8 command;
  u8 *temp;
  u8 *temp2;
  u8 *__base_D_081003CC;
  __base_D_081003CC = D_081003CC;
  temp = *((u8 **) (entity + 0xAC));
  source = temp;
  sprite = allocSpriteObject();
  if (sprite == 0)
  {
    goto fail;
  }
  *((u8 **) (entity + 0x38)) = sprite;
  allocWorkSlot(entity, 0, 0x34, 0);
  temp2 = *((u8 **) (entity + 0x3C));
  state = temp2;
  if (state == 0)
  {
    goto fail;
  }
  animTrack = state + 0x20;
  *((u32 *) (state + 8)) = *((u32 *) (entity + 0x24));
  *((u32 *) (entity + 0x24)) = (u32) sub_08090484;
  {
    s16 *src = *((s16 **) (source + 4));
    *((u32 *) (state + 0xC)) = ((s32) src[0]) << 16;
    *((u32 *) (state + 0x10)) = ((s32) src[1]) << 16;
  }
  frameCounterPtr = gMainWorkspace;
  flagPtr = frameCounterPtr + 0x18C2;
  result = *((u16 *) flagPtr);
  *((u16 *) sprite) |= result;
  *((u32 *) (sprite + 0x1C)) = 0x8000000C;
  __repair_phase_frameCounterPtr = gMainWorkspace;
  scrollTable = gCameraState;
  __repair_phase_frameCounterPtr += 0x18A8;
  scrollRow = ((*((u8 *) __repair_phase_frameCounterPtr)) + 1) * 0x40;
  scrollX = *((u32 *) ((scrollTable + 0x1278) + scrollRow));
  *((u32 *) (sprite + 0x14)) = (*((u32 *) (state + 0xC))) - ((scrollX + 0x8000) & 0xFFFF0000);
  effectResult = ((*((u8 *) __repair_phase_frameCounterPtr)) + 1) * 0x40;
  scrollTable += 0x127C;
  scrollYRaw = *((u32 *) (scrollTable + effectResult));
  *((u32 *) (sprite + 0x18)) = (*((u32 *) (state + 0x10))) - ((scrollYRaw + 0xFFFF8000) & 0xFFFF0000);
  result = sub_080904AC();
  *((u32 *) state) = result;
  if (result < 0)
  {
    goto fail;
  }
  initSpriteGraphics((s32) sprite, (s32) animTrack, (s32) (__base_D_081003CC + (result * 12)));
  *((u32 *) (state + 0x1C)) = (u32) (D_081003EC + ((*((u16 *) ((*inline_fn(source)) + 6))) * 2));
  __repair_phase_effectResult = allocEffectPart();
  *inline_fn(state) = __repair_phase_effectResult;
  if (__repair_phase_effectResult == 0)
  {
    goto fail;
  }
  goto main;
  fail:
  _call_via_r1((s32) entity, *((u32 *) (entity + 0x24)));

  return;
  main:
  *((u8 *) ((*inline_fn(state)) + 1)) = __repair_constant;

  *((u8 *) ((*inline_fn(state)) + 2)) = 8;
  *((u8 *) ((*inline_fn(state)) + 3)) = 0;
  *((u16 *) ((*inline_fn(state)) + 4)) = 0;
  *((u16 *) ((*inline_fn(state)) + 6)) = __repair_constant;
  *((u16 *) ((*inline_fn(state)) + 8)) = 8;
  *((u16 *) ((*inline_fn(state)) + 0xA)) = 0;
  *((u16 *) ((*inline_fn(state)) + 0xC)) = 0xFFF8;
  *((u16 *) ((*inline_fn(state)) + 0xE)) = 0;
  *((u32 *) ((*inline_fn(state)) + 0x10)) = (u32) sprite;
  *((u16 *) ((*inline_fn(state)) + 0x14)) = 0;
  *((u16 *) (state + 0x14)) = 0;
  *((u16 *) (state + 0x16)) = 0;
  *((u16 *) (entity + 2)) |= 0x80 << 5;
  slot_1 = *((s16 *) (entity + 0x22));
  *((u8 *) ((entity + 0x19) + (slot_1 * 2))) = 0;
  {
    s32 *callbacks = &gScriptCmdCallbackTable;
    startScriptStep((s32) (entity + 0x18), (s32) (entity + 0x22), *callbacks);
  }
  slot_2 = *((s16 *) (entity + 0x22));
  *((u8 *) ((entity + 0x19) + (slot_2 * 2))) += 1;
  {
    u8 *stepStream = entity + 0x18;
    slot_3 = *((s16 *) (entity + 0x22));
    command = *((u8 *) (stepStream + (slot_3 << 1)));
    _call_via_r1((s32) entity, *((u32 *) ((*((u32 *) (entity + 0x14))) + (command * 4))));
  }
}

