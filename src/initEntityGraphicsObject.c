extern void *allocSpriteObject(void);
extern void allocWorkSlot(void *, s32, s32, s32);
extern s32 findKindIndex(void);
extern void installUpdateHandler(void *, void *, void *);
extern void initSpriteGfx(void *, void *, s32, s32);
extern void sub_080C31E0(void *, s32);
extern void startScriptStep(void *, void *, s32);
extern void releaseActorEffectSubObject(void);
struct S_02025FF0 { u8 _0[0x18C2]; u16 f18C2; };
extern struct S_02025FF0 gMainWorkspace;
extern u32 gScriptCmdCallbackTable;
extern u8 D_08102F08[];
struct Entity {
  u8 _0[2]; u16 flags; u8 _1[0x14 - 4]; u32 funcTable; u8 _2[0x22 - 0x18];
  s16 animIdx; u32 handlerArg; u8 _3[0x38 - 0x28]; u32 gfx; u32 child;
  u8 _4[0x5C - 0x40]; u32 tableIdx;
};
struct GfxObj { u16 flags; u8 _0[0x1C - 2]; u32 kind; u8 _1[0x2A - 0x20]; u8 f2A; };
struct Child { u8 _0[0x1C]; u16 param; u8 _1[0x22 - 0x1E]; u16 result; };

/* Sets up an entity's graphics object and child, flags it as active, and dispatches
 * the function selected by its per-animation state byte. */
/* Sets up an entity's graphics object and child, flags it as active, and dispatches the function selected by its per-animation state byte. */ void initEntityGraphicsObject(struct Entity *entity)
{
  struct GfxObj *gfx;
  struct Child *child;
  u8 *childSub;
  s32 value;
  u8 *arg18;
  u32 v;
  u32 func;
  s16 i;
  u16 *arr;
  u16 *entry;
  gfx = allocSpriteObject();
  if (gfx == NULL) goto Lend;
  entity->gfx = (u32)gfx;
  allocWorkSlot(entity, 0, 0x48, 0);
  if (entity->child == 0) goto Lend;
  gfx->kind = 0x8000000B;
  child = (struct Child *)entity->child;
  childSub = ((u8 *)child) + 0x34;
  installUpdateHandler(entity, child, &releaseActorEffectSubObject);
  child->param = 0x68;
  value = findKindIndex();
  child->result = value;
  if ((value << 16) >= 0) goto Lcont;
Lend:
  sub_080C31E0(entity, entity->handlerArg);
  return;
Lcont:
  gfx->flags = gfx->flags | gMainWorkspace.f18C2;
  initSpriteGfx(gfx, childSub, D_08102F08[entity->tableIdx], 3);
  entity->flags = entity->flags | 0x1000;
  i = entity->animIdx;
  arr = (u16 *)entity;
  ((u8 *)(&arr[i]))[0x19] = 0;
  {
    u32 *handlerSlot = &gScriptCmdCallbackTable;
    arg18 = ((u8 *)entity) + 0x18;
    startScriptStep(arg18, ((u8 *)entity) + 0x22, *handlerSlot);
  }
  i = entity->animIdx;
  arr = (u16 *)entity;
  ((u8 *)(&arr[i]))[0x19] = ((u8 *)(&arr[i]))[0x19] + 1;
  i = entity->animIdx;
  arr = (u16 *)arg18;
  entry = &arr[i];
  v = ((u8 *)entry)[0];
  func = *((u32 *)(((u8 *)entity->funcTable) + (v * 4)));
  sub_080C31E0(entity, func);
}
