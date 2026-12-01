#define U8(p, o)  (*(u8 *)((u8 *)(p) + (o)))
#define U16(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define U32(p, o) (*(u32 *)((u8 *)(p) + (o)))
struct SpawnSprite
{
  u16 flags0;
  u8 pad2[0x12];
  u32 worldX;
  u32 worldY;
  u32 typeId;
  u8 pad20[0x60];
};
struct SpawnEntity
{
  u8 _0;
  u8 active;
  u8 kind;
  u8 variant;
  u16 gfxId;
  u16 extra0;
  u16 extra1;
  u16 extra2;
  u16 extra3;
  u16 gfxId2;
  u32 sprite;
};
struct LogicEntityRef
{
  u8 pad[0xC];
  struct SpawnEntity *entity;
};
struct SpawnLogic
{
  u8 pad0[4];
  u16 kind;
  u8 pad6[2];
  u32 moveX;
  u32 moveY;
  u8 pad10[0xC];
  s16 cfgIndex;
  u8 pad1E[0xA];
  struct SpawnEntity *entity;
  u8 pad2C[0x20];
};
struct SpawnSpriteDef
{
  u8 _pad[4];
  u16 gfxId;
  u16 gfxId2;
  u8 _08[0x20];
};
extern struct SpawnSprite *allocSpriteObject(void);
extern void sub_080C31E0(void *a, u32 b);
extern void installUpdateHandler(void *a, struct SpawnLogic *b, void (*c)(void));
extern void initWorkStateForKind(void *a, struct SpawnSprite *b, struct SpawnLogic *c, u32 d, u32 e);
extern void initSpriteGraphics(struct SpawnSprite *a, u8 *b, u8 *desc);
extern void setAnimationFrame(s32 obj, void *anim, s16 frame, u8 mode);
extern struct SpawnEntity *allocEffectPart(void);
extern void sub_08056B30(void *anim, s8 lastFrame, void *durations, u8 minDelay, u8 maxDelay);
extern void sub_080C31E4(u8 *a, s16 *b, u32 c);
extern void updateScriptedEffectObject(void);
extern u8 gEffectGfxTable[];
extern u8 gSpriteAnimDataTable[];
extern u8 gCameraState[];
extern u8 gMainWorkspace[];
extern u32 gMainObjTimerCallbacks;
extern u16 D_080CFBF8[];
void sub_080565B8(void *owner)
{
  u8 *__base_gSpriteAnimDataTable;
  struct SpawnLogic *logic;
  struct SpawnSprite *sprite;
  u32 savedAC;
  s32 zero;
  u8 *animData;
  u8 *__repair_phase_animData;
  struct LogicEntityRef *entityRef;
  u16 *attrTable;
  u32 *cmdTable;
  u8 *spriteTable;
  u8 *gfxTable;
  u8 *temp;
  u8 *temp2;
  struct SpawnEntity *temp3;
  savedAC = *((u32 *) (((u8 *) owner) + 0xAC));
  logic = (struct SpawnLogic *) (*((u32 *) (((u8 *) owner) + 0x3C)));
  animData = ((u8 *) logic) + 0x34;
  entityRef = (struct LogicEntityRef *) (((u8 *) logic) + 0x48);
  sprite = allocSpriteObject();
  if (sprite == NULL)
  {
    sub_080C31E0(owner, *((u32 *) (((u8 *) owner) + 0x24)));
    return;
  }
  *((u32 *) (((u8 *) owner) + 0x38)) = (u32) sprite;
  gfxTable = (u8 *) D_080CFBF8;
  {
    struct SpawnSpriteDef *def = (struct SpawnSpriteDef *) (gfxTable + (((s32) (*((u8 *) (((u8 *) entityRef) + 9)))) * 0x24));
    sprite->typeId = *((u32 *) def);
  }
  installUpdateHandler(owner, logic, updateScriptedEffectObject);
  initWorkStateForKind(owner, sprite, logic, savedAC, 0xF);
  {
    s32 idx = ((s32) (*((u8 *) (((u8 *) entityRef) + 9)))) * 0x24;
    temp = gfxTable + 4;
    savedAC = *((u32 *) (temp + idx)); logic->moveX = (*((u32 *) (((u8 *) owner) + 0x4C))) + savedAC;
  }
  {
    s32 idx = ((s32) (*((u8 *) (((u8 *) entityRef) + 9)))) * 0x24;
    temp2 = gfxTable + 8;
    logic->moveY = (*((u32 *) (((u8 *) owner) + 0x5C))) + (*((u32 *) (temp2 + idx)));
  }
  __base_gSpriteAnimDataTable = gSpriteAnimDataTable;
  initSpriteGraphics(sprite, animData, __base_gSpriteAnimDataTable + (((s32) logic->cfgIndex) * 12));
  {
    s16 frame = *((s16 *) ((gfxTable + (((s32) (*((u8 *) (((u8 *) entityRef) + 9)))) * 0x24)) + 0xC));
    setAnimationFrame((s32) sprite, animData, frame, 1);
  }
  logic->entity = allocEffectPart();
  if (logic->entity == NULL)
  {
    sub_080C31E0(owner, *((u32 *) (((u8 *) owner) + 0x24)));
    return;
  }
  zero = 0;
  logic->entity->active = 5; logic->entity->kind = 8; logic->entity->variant = 1;
  temp3 = logic->entity;
  attrTable = D_080CFBF8;
  spriteTable = gEffectGfxTable;
  temp3->gfxId = ((struct SpawnSpriteDef *) (spriteTable + (((s32) logic->cfgIndex) * 40)))->gfxId;
  logic->entity->extra0 = attrTable[0];
  logic->entity->extra1 = attrTable[1];
  logic->entity->extra2 = attrTable[2];
  logic->entity->extra3 = attrTable[3];
  logic->entity->gfxId2 = ((struct SpawnSpriteDef *) (spriteTable + (((s32) logic->cfgIndex) * 40)))->gfxId2;
  logic->entity->sprite = (u32) sprite;
  {
    s32 idx = ((s32) (*((u8 *) (((u8 *) entityRef) + 9)))) * 0x24;
    volatile char frame = *((s8 *) ((gfxTable + idx) + 0xE));
    sub_08056B30(entityRef, frame, *((void **) ((gfxTable + ((s32) frame)) + (idx + 0x10))), 4, 4);
  }
  {
    u8 *pt = gCameraState;
    u8 *sceneState = gMainWorkspace;
    u32 coordIndex;
    sceneState += 0x18A8;
    coordIndex = (((u32) (*sceneState)) + 1) * 0x40;
    sprite->worldX = logic->moveX - (((*((u32 *) ((gCameraState + 0x1278) + coordIndex))) + 0x8000) & 0xFFFF0000);
    coordIndex = (((u32) (*sceneState)) + 1) * 0x40;
    sprite->worldY = logic->moveY - (((*((u32 *) ((pt + 0x127C) + coordIndex))) + 0xFFFF8000) & 0xFFFF0000);
  }
  *((u16 *) (((u8 *) owner) + 0x02)) = 0x1000 | (*((u16 *) (((u8 *) owner) + 0x02)));
  *((u8 *) (((u8 *) owner) + (0x19 + (((s16) (*((u16 *) (((u8 *) owner) + 0x22)))) * 2)))) = zero;
  cmdTable = &gMainObjTimerCallbacks; __repair_phase_animData = ((u8 *) owner) + 0x18;
  sub_080C31E4(__repair_phase_animData, (s16 *) (((u8 *) owner) + 0x22), *cmdTable);
  {
    s16 slot = *((s16 *) (((u8 *) owner) + 0x22));
    u8 *counterPtr = (u8 *) ((((s32) slot) * 2) + ((u32) owner));
    counterPtr[0x19] = (u8) (counterPtr[0x19] + 1);
  }
  {
    s16 slot2 = *((s16 *) (((u8 *) owner) + 0x22));
    u8 *entry = __repair_phase_animData + (((s32) slot2) * 2);
    sub_080C31E0(owner, *((u32 *) ((((u32) (*entry)) * 4) + (*((u32 *) (((u8 *) owner) + 0x14))))));
  }
}

