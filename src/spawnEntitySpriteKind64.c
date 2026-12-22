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

/* Spawns a kind-0x64 child sprite for an entity: allocates the sprite and work
 * slot, installs its graphics id, animation and attribute bit, marks the entity
 * ready, then advances its current script step and dispatches that step's
 * handler. Allocation failures run the entity's saved cleanup callback. */
void spawnEntitySpriteKind64(void *entity)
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
  *((s32*)(((char*)sprite)+0x1C)) = 0x32;
  work = *((void**)(((char*)entity)+0x3C));
  gfxInit = ((char*)work)+0x34;
  zero = 0;
  *((s16*)(((char*)work)+0x1C)) = 0x64;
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
  setAnimationFrame(sprite, gfxInit, 0x0D, 0);
  *((u16*)(((char*)sprite)+2)) |= 0x400;
  *((u8*)(((char*)entity)+0x4C)) = (u8)zero;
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
