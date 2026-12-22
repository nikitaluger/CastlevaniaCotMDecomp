extern void allocWorkSlot(void *, s32, s32, s32);
extern void *allocSpriteObject(void);
extern void initSpriteGraphics(void *, void *, void *);
extern void setAnimationFrame(void *, void *, s32, s32);
extern s32 findKindIndex(void);
extern void sub_080C31E0(void *, s32);
extern void invokeScriptStep(void *, void *, s32);
struct MainWorkspace { u8 _0[0x18C2]; u16 gfxFlags; };
extern struct MainWorkspace gMainWorkspace;
extern u8 gSpriteAnimDataTable[];

/* Spawn and initialize the sprite for a script entity: allocate a sprite and a
 * work slot, choose the animation kind and graphics table, install the graphics
 * id and first frame, mark the entity ready, then advance the current script
 * step and dispatch its handler. Allocation failures run the saved callback. */
void scriptCmdSpawnEntitySprite(void *entity)
{
  void *sprite;
  void *work;
  void *gfxInit;
  s32 kind;
  s32 zero;
  u8 *stepStream;
  void **callbackTable;
  s32 *stepHandlers;
  u8 *step;

  sprite = allocSpriteObject();
  if (sprite == NULL) {
    sub_080C31E0(entity, *((s32*)(((char*)entity)+0x24)));
    return;
  }
  *((void**)(((char*)entity)+0x38)) = sprite;
  allocWorkSlot(entity, 0, 0x48, 0);
  if ((*((vu32*)(((char*)entity)+0x3C))) == 0) {
    sub_080C31E0(entity, *((s32*)(((char*)entity)+0x24)));
    return;
  }
  *((s32*)(((char*)sprite)+0x1C)) = 0x80000009;
  work = *((void**)(((char*)entity)+0x3C));
  gfxInit = ((char*)work)+0x34;
  zero = 0;
  *((s16*)(((char*)work)+0x1C)) = 0x4C;
  kind = findKindIndex();
  *((s16*)(((char*)work)+0x22)) = (s16)kind;
  if (((s32)(((u32)kind)<<16)) < 0) {
    sub_080C31E0(entity, *((s32*)(((char*)entity)+0x24)));
    return;
  }
  kind = *((s16*)(((char*)work)+0x22));
  kind <<= 6;
  kind += 0x200;
  kind &= 0xFC0;
  *((u16*)sprite) = (u16)kind;
  *((u16*)sprite) = (u16)(kind | gMainWorkspace.gfxFlags);
  initSpriteGraphics(sprite, gfxInit, (void*)(((s32)(*((s16*)(((char*)work)+0x1C)))*0xC) + (s32)gSpriteAnimDataTable));
  setAnimationFrame(sprite, gfxInit, 0x0B, 0);
  *((u8*)(((char*)sprite)+0x2A)) &= 0xBF;
  *((u8*)(((char*)entity)+0x7C)) = (u8)zero;
  *((u16*)(((char*)entity)+0x02)) |= 0x1000;
  {
    u8 *stepEntry = (u8*)((((s16)(*((s16*)(((char*)entity)+0x22))))*2) + ((u32)entity));
    stepEntry[0x19] = (u8)zero;
  }
  callbackTable = (void**)MAIN_OBJ_TIMER_CALLBACK_TABLE;
  stepStream = ((char*)entity)+0x18;
  invokeScriptStep(stepStream, ((char*)entity)+0x22, (s32)(*callbackTable));
  {
    u8 *stepEntry = (u8*)((((s16)(*((s16*)(((char*)entity)+0x22))))*2) + ((u32)entity));
    stepEntry[0x19] = stepEntry[0x19] + 1;
  }
  step = stepStream + (((s16)(*((s16*)(((char*)entity)+0x22))))*2);
  {
    u8 stepByte = *step;
    stepHandlers = *((s32**)(((char*)entity)+0x14));
    sub_080C31E0(entity, stepHandlers[stepByte]);
  }
}
