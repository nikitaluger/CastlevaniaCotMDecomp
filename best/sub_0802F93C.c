extern void *allocSpriteObject(void);
extern s32 allocWorkSlot(u8 *, s32, s32, s32);
extern s32 findKindIndex(s32);
extern void initSpriteGraphics(u8 *, u8 *, s32);
extern void *allocEffectPart(void);
extern void registerScriptObject(u8 *, s32);
extern void sub_080300B8(void *);
extern void sub_080C31E0(u8 *, void *);
extern s32 invokeScriptStep(u8 *, u8 *, s32);
extern void updateFacingFlipTimer(void *, void *, u16 *, int, s32);
extern void setAnimationFrame(s32, void *, u16, u8);
extern void *sub_080301E8(void *, s32);
extern void *spawnObject(void *, s32);
struct SpriteDef
{
  u8 _0;
  u8 kind;
  u8 subkind;
  u8 state;
  u16 tile;
  u16 f6;
  u16 f8;
  u16 fA;
  u16 fC;
  u16 mode;
  u32 sprite;
  u16 zero;
};
struct SpawnedObject
{
  u8 _0[8];
  s32 x;
  s32 y;
  u32 f10;
  u32 f14;
  u32 frameIndex;
  s16 kind;
  u8 _1E[4];
  s16 kindIndex;
  u32 callback;
  struct SpriteDef *spriteDef;
};
struct ScriptRef
{
  s16 value0;
  s16 value1;
  s16 type;
  s16 flags;
};
struct ScriptRefHolder
{
  u8 _0[4];
  struct ScriptRef *ref;
};
struct ScriptThread
{
  u8 _0[2];
  u16 flags;
  u8 _4[0x22 - 4];
  s16 stateIndex;
  u8 _24[0x38 - 0x24];
  u8 *sprite;
  struct SpawnedObject *state;
  u8 _40[0x4C - 0x40];
  s16 f4C;
  u8 _4E[6];
  s16 f54;
  u8 _56[0xAC - 0x56];
  struct ScriptRefHolder *refHolder;
};
struct S_02025FF0
{
  u8 _0[0x18A8];
  u8 mapIndex;
  u8 _18A9[0x19];
  u16 gfxFlag;
};
extern struct S_02025FF0 gMainWorkspace;
struct S_02021E90
{
  u8 _0[0x1278];
  u32 cameraX;
  u32 cameraY;
};
extern struct S_02021E90 gCameraState;
struct KindTable
{
  u16 tile;
  s16 frame;
  u16 mode;
  u8 _6[0x14 - 6];
};
extern struct KindTable gSpriteKindTable[];
extern u16 D_080CEB28[];
extern u8 gSpriteAnimDataTable[];
void sub_0802F93C(struct ScriptThread *thread)
{
    s32 carry;
  u8 *kindTable;
  struct SpawnedObject *work;
  u8 *sprite;
  struct SpawnedObject *newWork;
  u8 *volatile anim;
  u32 zero;
  struct ScriptRefHolder *refHolder;
  u8 *spriteDefPtr;
  s32 kindIndex;
  u32 attrs;
  u32 attrs_web;
  s32 *lit;
  u8 *temp;
    u16 f;
    u8 *base;
    void **slot;
    void *obj;
    u8 *stateBytePtr;
    u8 *stateByte;
  { refHolder = thread->refHolder; }
  sprite = allocSpriteObject();
  if (sprite == NULL)
  {
    sub_080C31E0((u8 *) thread, *((void **) (((u8 *) thread) + 0x24)));
    return;
  }
  do { { thread->sprite = sprite; } } while (0);
  do { { allocWorkSlot((u8 *) thread, 0, 0x58, 0); } } while (0);
  do { { newWork = thread->state; } } while (0);
  if (newWork == NULL)
  {
    sub_080C31E0((u8 *) thread, *((void **) (((u8 *) thread) + 0x24)));
    return;
  }
  work = newWork;
  anim = ((u8 *) work) + 0x34;
  do { { work->callback = *((u32 *) (((u8 *) thread) + 0x24)); } } while (0);
  *((u32 *) (((u8 *) thread) + 0x24)) = (u32) sub_080300B8;
  zero = 0;
  work->kind = 0x0A;
  temp = (u8 *) gSpriteKindTable;
  kindTable = temp;
  work->frameIndex = ((struct KindTable *) kindTable)[work->kind].frame;
  attrs = ((s16) refHolder->ref->value0); work->x = attrs << 16;
  work->y = ((s16) refHolder->ref->value1) << 16;
  kindIndex = findKindIndex(work->kind);
  work->kindIndex = kindIndex;
  if (((s32) (kindIndex << 16)) < 0)
  {
    sub_080C31E0((u8 *) thread, *((void **) (((u8 *) thread) + 0x24)));
    return;
  }
  initSpriteGraphics(sprite, anim, ((s32) gSpriteAnimDataTable) + (work->kind * 0xC));
  spriteDefPtr = allocEffectPart();
  work->spriteDef = (struct SpriteDef *) spriteDefPtr;
  if (spriteDefPtr == NULL)
  {
    sub_080C31E0((u8 *) thread, *((void **) (((u8 *) thread) + 0x24)));
    return;
  }
  work->spriteDef->kind = 0;
  work->spriteDef->subkind = 8;
  work->spriteDef->state = 1;
  work->spriteDef->tile = ((struct KindTable *) kindTable)[work->kind].tile;
  work->spriteDef->f6 = D_080CEB28[0];
  work->spriteDef->f8 = D_080CEB28[1];
  work->spriteDef->fA = D_080CEB28[2];
  work->spriteDef->fC = D_080CEB28[3];
  (*work).spriteDef->mode = ((struct KindTable *) kindTable)[work->kind].mode;
  work->spriteDef->sprite = (u32) sprite;
  work->spriteDef->zero = zero;
  attrs = (((*((u16 *) sprite)) & 0xC00) | (((*((s16 *) (((u8 *) work) + 0x22))) << 6) + 0x200)) | (((*((u16 *) (((u8 *) work) + 0x22))) + 8) << 12);
  *((u16 *) sprite) = attrs;
  *((u16 *) sprite) = attrs | gMainWorkspace.gfxFlag;
  *((u32 *) (sprite + 0x1C)) = 0x8000000A;
  kindTable = (u8 *) (&gCameraState);
  {
    u32 coordOff;
    coordOff = 0x1278;
    *((u32 *) (sprite + 0x14)) = work->x - (((*((u32 *) ((kindTable + coordOff) + ((gMainWorkspace.mapIndex + 1) << 6)))) + 0x8000) & 0xFFFF0000);
  }
  do
  {
    {
      u32 coordOff;
      coordOff = 0x127C;
      *((u32 *) (sprite + 0x18)) = work->y - (((*((u32 *) ((kindTable + coordOff) + ((gMainWorkspace.mapIndex + 1) << 6)))) + 0xFFFF8000) & 0xFFFF0000);
    }
  }
  while (0);
  temp = ((u8 *) work) + 0x48;
  *((u16 *) (temp + 8)) = zero;
*((u16 *) (temp + 0xC)) = zero;
  *((u16 *) (temp + 0xA)) = zero;
  
  updateFacingFlipTimer((void *) sprite, (void *) work, (u16 *) (((u8 *) work) + 0x52), 0x3C, 0x5A);
  {
    f = refHolder->ref->flags;
    if ((f & 2) == 0)
    {
      work->f10 = 0;
    }
    if (refHolder->ref->flags & 1)
    {
      *((u16 *) (sprite + 2)) |= 0x10;
    }
    else
    {
      *((u16 *) (sprite + 2)) &= 0xFFEF;
    }
  }
  setAnimationFrame((s32) sprite, (void *) anim, 0, 1);
  {
    base = (u8 *) &gMainWorkspace;
    slot = (void **) (base + 0x1870);

    carry = sub_080301E8((*slot), 0xD6);

    { obj = carry; carry = obj; }
    *((void **) (((u8 *) work) + 0x48)) = obj;
    if (obj == NULL)
    {
      sub_080C31E0((u8 *) thread, *((void **) (((u8 *) thread) + 0x24)));
      return;
    }
    obj = spawnObject(*slot, 0xD6);
    *((void **) (((u8 *) work) + 0x4C)) = obj;
    if (obj != NULL)
    {
      goto both_ok;
    }
    sub_080C31E0(*((u8 **) (((u8 *) work) + 0x48)), *((void **) (*((u8 **) (((u8 *) work) + 0x48)) + 0x24)));
    sub_080C31E0((u8 *) thread, *((void **) (((u8 *) thread) + 0x24)));
    return;
  }
both_ok:
  *((u16 *) (*((u8 **) (((u8 *) work) + 0x48)) + 0x6C)) = 1;
  *((u16 *) (*((u8 **) (((u8 *) work) + 0x4C)) + 0x6C)) = 2;
  do { { registerScriptObject((u8 *) thread, 0); } } while (0);
  do { { thread->flags |= 0x1000; } } while (0);
  *((u8 *) ((((u8 *) thread) + (2 * thread->stateIndex)) + 0x19)) = 0;
  lit = (s32 *) 0x08671BB0;
  do { { invokeScriptStep(((u8 *) thread) + 0x18, ((u8 *) thread) + 0x22, *lit); } } while (0);
  {
    
    do { do { attrs = ((u32) thread->stateIndex); carry = 2 * attrs; } while (0); } while (0);
    do { { carry += (u32) thread; } } while (0);
    do { stateBytePtr = (u8 *) carry; } while (0);
    attrs_web = (*((u8 *) (stateBytePtr + 0x19))); *((u8 *) (stateBytePtr + 0x19)) = attrs_web + 1;
  }
  {
    stateByte = ((u8 *) thread) + 0x18;
    stateByte += thread->stateIndex * 2;
    do
    {
      {
        sub_080C31E0((u8 *) thread, (void *) (*((s32 *) ((*((u8 **) (((u8 *) thread) + 0x14))) + ((*stateByte) * 4)))));
      }
    }
    while (0);
  }
  return;
  sub_080C31E0((u8 *) thread, *((void **) (((u8 *) thread) + 0x24)));
}
