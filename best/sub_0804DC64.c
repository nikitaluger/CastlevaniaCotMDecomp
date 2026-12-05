struct E5B
{
  u8 _0[2];
  u16 flags;
  u8 _4[0x10];
  u32 dispatch;
  u8 _18[0xA];
  s16 step;
  u32 handler;
  u8 _28[0x10];
  u32 sprite;
  u32 state;
  u8 _40[0x6C];
  u32 params;
};
struct S5B
{
  u8 _0[8];
  s32 x;
  s32 y;
  u32 f10;
  u32 f14;
  u32 param;
  s16 kind;
  u8 _1E[4];
  s16 animSlot;
  u32 saved;
  u32 part0;
  u8 _2C[0x1C];
  u16 layerMode;
  u16 layerKind;
  u8 _4C[4];
  u32 part1;
  u32 part2;
  u32 part3;
};
struct Spr5B
{
  u16 oam;
  u8 _2[0x12];
  u32 sx;
  u32 sy;
  u32 gfxId;
};
struct Coord5B
{
  s16 x;
  s16 y;
};
struct Params5B
{
  u8 _0[4];
  struct Coord5B *coord;
};
extern u8 D_080CB2B8[];
extern u8 D_080CBDD0[];
extern u8 D_080CD400[];
extern u8 D_080CF9DC[];
extern u8 D_080CF9FC[];
extern u8 gMainWorkspace[];
extern u8 gCameraState[];
extern u32 gScriptCmdCallbackTable[];
extern void *allocSpriteObject(void);
extern void allocWorkSlot(void *, u32, u32, u32);
extern s32 findKindIndex(s32);
extern void initSpriteGraphics(u8 *, u8 *, void *);
extern void *allocEffectPart(void);
extern void setAnimationFrame(u8 *,  u8 *);
extern void copyParamGroupsFromTable(u8 *, u8 *);
extern void sub_08013C8C(u8 *, s32);
extern void updateFacingFlipTimer(u8 *, u8 *, u16 *, s32, s32);
extern s32 getSpriteFacingSign(u8 *);
extern void sub_0804E410(void *);
extern void sub_080C31E0(void *, u32);
extern void startScriptStep(void *, void *, u32);
struct __rows_ext_4
{
  char pad[0x8];
  struct 
  {
    u32 m0;
  } e[1];
};
struct __rows_D_080CF9FC_8
{
  struct 
  {
    u16 m0;
    u16 m2;
    u16 m4;
    u16 m6;
  } e[1];
};
void sub_0804DC64(struct E5B *entity)
{
int __repair_constant = 8;

    u8 *__base_gMainWorkspace;
  char *__repair_addr;
  unsigned char *__repair_loop_constant;
  struct Spr5B *sprite;
  struct S5B *state;
  struct Params5B *params;
  struct Coord5B *coord;
  u8 *gfxInit;
  u8 *ext;
  u8 *part_1;
  u8 *part_2;
  u8 *gfxAttrs;
  u32 i;
  s32 slot;
  u32 attr;
  u32 scrollIdx;
  u8 *camera;
  u8 *ws;
  u32 facing;
  u32 facing_1;
  u32 temp;
  u8 *__base_D_080CF9DC;
  __base_D_080CF9DC = D_080CF9DC;
  sprite = (struct Spr5B *) allocSpriteObject();
  if (sprite == NULL)
  {
    goto fail;
  }
  temp = (u32) sprite;
  entity->sprite = temp;
  allocWorkSlot(entity, 0, 0x60, 0);
  state = (struct S5B *) entity->state;
  if (state == NULL)
  {
    goto fail;
  }
  state->saved = entity->handler;
  entity->handler = (u32) sub_0804E410;
  state->kind = 0x5B;
  gfxAttrs = D_080CB2B8 + (0x5B * 20);
  __repair_addr = (char *) (gfxAttrs + 2);
  state->param = *((s16 *) __repair_addr);
  params = (struct Params5B *) entity->params;
  coord = params->coord;
  attr = ((s32) coord->x); state->x = attr << 16;
  state->y = ((s32) coord->y) << 16;
  slot = findKindIndex(0x5B);
  state->animSlot = (s16) slot;
  if (((s32) (slot << 16)) < 0)
  {
    goto fail;
  }
  initSpriteGraphics((u8 *) sprite, gfxInit, (void *) (D_080CD400 + (state->kind * 12)));
  part_1 = (u8 *) allocEffectPart();
  state->part0 = (u32) part_1;
  if (part_1 == 0)
  {
    goto fail;
  }
  part_1[1] = 0;
  part_1[2] = __repair_constant;
  part_1[3] = 1;
  *((u16 *) (part_1 + 4)) = (unsigned short) (*((u16 *) gfxAttrs));
  *((u16 *) (part_1 + 6)) = *((u16 *) __base_D_080CF9DC);
  *((u16 *) (part_1 + 8)) = *((u16 *) (__base_D_080CF9DC + 2));
  *((u16 *) (part_1 + 0xA)) = *((u16 *) (__base_D_080CF9DC + 4));
  *((u16 *) (part_1 + 0xC)) = *((u16 *) (__base_D_080CF9DC + 6));
  *((u16 *) (part_1 + 0xE)) = *((u16 *) (gfxAttrs + 4));
  *((u32 *) (part_1 + 0x10)) = (u32) sprite;
  *((u16 *) (part_1 + 0x14)) = 0;
  attr = (((*((u16 *) sprite)) & 0xC00) | ((((s32) ((s16) state->animSlot)) << 6) + 0x200)) | ((((u32) ((u16) state->animSlot)) + 8) << 12);
  sprite->gfxId = 0x8000000A;
  *((u16 *) sprite) = (u16) attr;
  __base_gMainWorkspace = gMainWorkspace;
  *((u16 *) sprite) = (u16) (attr | (*((u16 *) (__base_gMainWorkspace + 0x18C2))));
  do { do { do { camera = gCameraState; } while (0); } while (0); } while (0);
  ws = __base_gMainWorkspace + 0x18A8;
  scrollIdx = (((u32) (*ws)) + 1) * 0x40;
  sprite->sx = state->x - (((*((u32 *) ((gCameraState + 0x1278) + scrollIdx))) + 0x8000) & 0xFFFF0000);
  
  do { facing_1 = (((u32) (*ws)) + 1) * 0x40; sprite->sy = state->y - (((*((u32 *) ((camera + 0x127C) + facing_1))) + 0xFFFF8000) & 0xFFFF0000); } while (0);
  ext = ((u8 *) state) + 0x48;
  *((u16 *) ext) = 0;
  *((u16 *) (ext + 2)) = 0x5A;
  i = 0;
  __repair_loop_constant = D_080CBDD0;
  do
  {
    part_2 = (u8 *) allocEffectPart();
    ((struct __rows_ext_4 *) ext)->e[i].m0 = (u32) part_2;
    if (part_2 == 0)
    {
      goto fail;
    }
    part_2[1] = 0;
    part_2[3] = 1;
    part_2[2] = 8;
    *((u16 *) (part_2 + 4)) = *((u16 *) ((__repair_loop_constant + (0x5B * 40)) + 4));
    *((u16 *) (part_2 + 6)) = ((struct __rows_D_080CF9FC_8 *) D_080CF9FC)->e[i].m0;
    *((u16 *) (part_2 + 8)) = ((struct __rows_D_080CF9FC_8 *) D_080CF9FC)->e[i].m2;
    *((u16 *) (part_2 + 0xA)) = ((struct __rows_D_080CF9FC_8 *) D_080CF9FC)->e[i].m4;
    *((u16 *) (part_2 + 0xC)) = ((struct __rows_D_080CF9FC_8 *) D_080CF9FC)->e[i].m6;
    i++;
    *((u16 *) (part_2 + 0xE)) = *((u16 *) ((__repair_loop_constant + (0x5B * 40)) + 6));
    *((u32 *) (part_2 + 0x10)) = (u32) sprite;
    *((u16 *) (part_2 + 0x14)) = 0;
  }
  while ((i - 1) <= (1 - 1));
  part_2 = (u8 *) allocEffectPart();
  *((u32 *) (ext + 0x10)) = (u32) part_2;
  if (part_2 == 0)
  {
    goto fail;
  }
  do { part_2[3] = 1;
  part_2[1] = 0;
  part_2[2] = __repair_constant;
  *((u16 *) (part_2 + 4)) = *((u16 *) (D_080CB2B8 + (0x5B * 20)));
  *((u16 *) (part_2 + 6)) = *((u16 *) (D_080CF9FC + 0x10));
  *((u16 *) (part_2 + 8)) = *((u16 *) (D_080CF9FC + 0x12));
  *((u16 *) (part_2 + 0xA)) = *((u16 *) (D_080CF9FC + 0x14));
  *((u16 *) (part_2 + 0xC)) = *((u16 *) (D_080CF9FC + 0x16));
  *((u16 *) (part_2 + 0xE)) = *((u16 *) ((D_080CB2B8 + (0x5B * 20)) + 6)); } while (0);
  *((u32 *) (part_2 + 0x10)) = (u32) sprite;
  *((u16 *) (part_2 + 0x14)) = 0;
  updateFacingFlipTimer((u8 *) sprite, (u8 *) state, (u16 *) ext, 0x5A, 0x78);
  facing = (u32) getSpriteFacingSign((u8 *) sprite);
  if (((s32) facing) > 0)
  {
    state->f10 = 0xC0 << 7;
  }
  else
  {
    state->f10 = 0xFFFFA000;
  }
  setAnimationFrame((u8 *) sprite,  gfxInit);
  copyParamGroupsFromTable(ext, (u8 *) sprite);
  sub_08013C8C(ext, 0);
  entity->flags |= 0x1000;
  ext = (u8 *) (((u32) entity) + (((u32) entity->step) * 2));
  ext[0x19] = 0;
  startScriptStep(((u8 *) entity) + 0x18, ((u8 *) entity) + 0x22, gScriptCmdCallbackTable[0]);
  ext[0x19] = (u8) (ext[0x19] + 1);
  ext = (((u8 *) entity) + (((u32) entity->step) * 2)) + 0x18;
  do
  {
    do
    {
      sub_080C31E0(entity, *((u32 *) (entity->dispatch + (((u32) (*ext)) * 4))));
    }
    while (0);
  }
  while (0);
  return;
  fail:
  sub_080C31E0(entity, entity->handler);

}

