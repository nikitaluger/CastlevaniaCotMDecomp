extern u8 *allocSpriteObject(void);
extern s32 allocWorkSlot(u8 *,  s32);
extern s32 sub_08097A48(void);
extern s32 allocMotionTracker(void);
extern void initSpriteGraphics(s32, s32, s32);
extern void sub_080C31E0(void *, s32);
extern void sub_080C31E4(void *, void *, s32);
extern void sub_080979A4(void *);
extern void sub_080979C4(void *);
extern u8 gCameraState[];
extern u8 gMainWorkspace[];
extern s32 gMainObjTimerCallbacks;
struct __rows_stepStream_2
{
  struct 
  {
    u8 m0;
    char p1[0x1];
  } e[1];
};
inline static u16 inline_fn(s16 *arg0)
{
  return (u16) arg0[1];
}

void sub_08097294(u8 *entity)
{
  s16 *src;
  u8 *source;
  u8 *sprite;
  u8 *state;
  u8 *animTrack;
  s32 result;
  s32 effectResult;
  u8 *scrollTable;
  u8 *frameCounterPtr;
  u8 *frameCounterPtr_w1;
  u32 scrollRow;
  u32 scrollRow_w1;
  u32 scrollX;
  u32 scrollYRaw;
  s32 slot_1;
  unsigned long long command;
  s32 zero;
  u32 cseOff;
    u8 *__base_gMainWorkspace;

    __base_gMainWorkspace = gMainWorkspace;
  source = *((u8 **) (entity + 0xAC));
  sprite = allocSpriteObject();
  if (sprite != 0)
  {
    *((u8 **) (entity + 0x38)) = sprite;
    allocWorkSlot(entity,  0);
    state = *((u8 **) (entity + 0x3C));
    if (state != 0)
    {
      animTrack = state + 0x1C;
      *((u32 *) (state + 8)) = *((u32 *) (entity + 0x24));
      *((u32 *) (entity + 0x24)) = ((u32) sub_080979A4) + 1;
      {
        src = *((s16 **) (source + 4));
        *((u32 *) (state + 0xC)) = ((s32) src[0]) << 16;
        *((u32 *) (state + 0x10)) = ((s32) src[1]) << 16;
      }
      cseOff = 0x18C2;
      frameCounterPtr = __base_gMainWorkspace + cseOff;
      *((u16 *) sprite) |= *((u16 *) frameCounterPtr);
      zero = 0;
      *((u32 *) (sprite + 0x1C)) = 0x8000000C;
      frameCounterPtr_w1 = __base_gMainWorkspace + (cseOff - 0x1A);
      scrollRow = ((*((u8 *) frameCounterPtr_w1)) + 1) * 0x40;
      scrollTable = gCameraState;
      scrollX = *((u32 *) ((scrollTable + 0x1278) + scrollRow));
      *((u32 *) (sprite + 0x14)) = (*((u32 *) (state + 0xC))) - ((scrollX + 0x8000) & 0xFFFF0000);
      scrollRow_w1 = ((*((u8 *) frameCounterPtr_w1)) + 1) * 0x40;
      scrollYRaw = *((u32 *) ((scrollTable + 0x127C) + scrollRow_w1));
      *((u32 *) (sprite + 0x18)) = (*((u32 *) (state + 0x10))) - ((scrollYRaw + 0xFFFF8000) & 0xFFFF0000);
      result = sub_08097A48();
      *((u32 *) state) = result;
      if (result >= 0)
      {
        initSpriteGraphics((s32) sprite, (s32) animTrack, ((s32) 0x08100B80) + (result * 12));
        effectResult = allocMotionTracker();
        *((u32 *) (state + 4)) = effectResult;
        if (effectResult != 0)
        {
          *((u8 *) (effectResult + 1)) = 7;
          *((u16 *) (effectResult + 2)) = zero;
          {
            src = *((s16 **) (source + 4));
            *((u16 *) (effectResult + 4)) = (u16) src[0];
            *((u16 *) (effectResult + 6)) = inline_fn(src) + 1;
          }
          *((u16 *) (effectResult + 8)) = 8;
          *((u16 *) (effectResult + 0xA)) = 0x30;
          *((u32 *) (effectResult + 0xC)) = (u32) entity;
          *((u16 *) (state + 0x14)) = zero;
          *((u16 *) (state + 0x16)) = zero;
          *((u16 *) (state + 0x18)) = zero;
          *((u32 *) (entity + 0x9C)) = ((u32) sub_080979C4) + 1;
          *((u16 *) (entity + 2)) |= 0x1000;
          slot_1 = *((s16 *) (entity + 0x22));
          *((u8 *) ((entity + 0x19) + (slot_1 * 2))) = zero;
          sub_080C31E4(entity + 0x18, entity + 0x22, *((s32 *) 0x08671BB0));
          zero = *((s16 *) (entity + 0x22));
          *((u8 *) ((entity + 0x19) + (zero * 2))) += 1;
          {
            u8 *stepStream = entity + 0x18;
            command = ((struct __rows_stepStream_2 *) stepStream)->e[zero].m0;
            sub_080C31E0(entity, *((u32 *) ((*((u32 *) (entity + 0x14))) + (command * 4))));
          }
          return;
        }
      }
    }
  }
  fail:
  sub_080C31E0(entity, *((u32 *) (entity + 0x24)));

}

