extern void *sub_0800355C(void);
extern void sub_080168C(void *, s32, s32, s32);
extern s16 sub_08013C2C(s32);
extern void sub_0801131C(void *, void *, s32);
extern void sub_08011368(void *, void *, s32, s32);
extern void *sub_08016190(void);
extern void sub_080C31E0(void *, u32);
extern void startScriptStep(void *, void *, u32);
extern void sub_08016664(void *, s32);
extern s32 sub_08014938(s32);
extern void sub_0801468C(void *);
extern void *sub_0805FB24(void *, s32);
extern void sub_08026920(void);
extern u16 gSpriteAnimDataTable[];
extern u16 D_080CE908[];
extern u16 gSpriteKindTable[];
extern u8 gMainWorkspace[];
extern u8 gCameraState[];
extern u32 gScriptCmdCallbackTable[];
void sub_08025C24(u8 *entity)
{
  u32 key;
  u8 *__base_gMainWorkspace;
  u16 *__base_gSpriteKindTable;
  u8 *params;
  u8 *coord;
  u8 *sprite;
  u8 *work;
  u8 *gfxInit;
  u8 *layer;
  u32 attrs_1;
  u32 attrs_2;
  s32 i;
  s16 rotation;
  params = *((u8 **) (entity + 0xAC));
  sprite = sub_0800355C();
  if (sprite == NULL)
  {
    sub_080C31E0(entity, *((u32 *) (entity + 0x24)));
    return;
  }
  *((u8 **) (entity + 0x38)) = sprite;
  sub_080168C(entity, 0, 0x108, 0);
  work = *((u8 **) (entity + 0x3C));
  if (work == NULL)
  {
    sub_080C31E0(entity, *((u32 *) (entity + 0x24)));
    return;
  }
  gfxInit = (void *) ((0x34) + (s32) work);
  *((u32 *) (work + 0x24)) = *((u32 *) (entity + 0x24));
  *((u32 *) (entity + 0x24)) = (u32) sub_08026920;
  coord = *((u8 **) (params + 4));
  switch (*((s16 *) (coord + 4)))
  {
    case 0xAC:
      *((s16 *) (work + 0x1C)) = 0x4B;
      break;

    case 0xAD:
      *((s16 *) (work + 0x1C)) = 0x8A;
      break;

    case 0xAE:
      *((s16 *) (work + 0x1C)) = 0x8B;
      break;

    case 0xAF:
      *((s16 *) (work + 0x1C)) = 0x8C;
      break;

  }

  __base_gSpriteKindTable = gSpriteKindTable;
  *((u32 *) (work + 0x18)) = *((s16 *) ((__base_gSpriteKindTable + (((*((s16 *) (work + 0x1C))) * 5) * 4)) + 2));
  *((u32 *) (work + 8)) = ((s32) (*((s16 *) (coord + 0)))) << 16;
  *((u32 *) (work + 0xC)) = ((s32) (*((s16 *) (coord + 2)))) << 16;
  rotation = sub_08013C2C(*((s16 *) (work + 0x1C)));
  *((s16 *) (work + 0x22)) = rotation;
  if ((rotation << 16) < 0)
  {
    sub_080C31E0(entity, *((u32 *) (entity + 0x24)));
    return;
  }
  sub_0801131C(sprite, gfxInit, 0x080CD400 + ((*((s16 *) (work + 0x1C))) * 12));
  layer = sub_08016190();
  *((u8 **) (work + 0x28)) = layer;
  if (layer == NULL)
  {
    sub_080C31E0(entity, *((u32 *) (entity + 0x24)));
    return;
  }
  ((u8 *) (*((u8 **) (work + 0x28))))[1] = 0;
  ((u8 *) (*((u8 **) (work + 0x28))))[2] = 8;
  ((u8 *) (*((u8 **) (work + 0x28))))[3] = 1;
  *((u16 *) (((u8 *) (*((u8 **) (work + 0x28)))) + 4)) = *((u16 *) ((__base_gSpriteKindTable + (((*((s16 *) (work + 0x1C))) * 5) * 4)) + 4));
  *((u16 *) (((u8 *) (*((u8 **) (work + 0x28)))) + 6)) = D_080CE908[0];
  *((u16 *) (((u8 *) (*((u8 **) (work + 0x28)))) + 8)) = D_080CE908[1];
  *((u16 *) (((u8 *) (*((u8 **) (work + 0x28)))) + 0xA)) = D_080CE908[2];
  *((u16 *) (((u8 *) (*((u8 **) (work + 0x28)))) + 0xC)) = D_080CE908[3];
  *((u16 *) (((u8 *) (*((u8 **) (work + 0x28)))) + 0xE)) = *((u16 *) ((__base_gSpriteKindTable + (((*((s16 *) (work + 0x1C))) * 5) * 4)) + 6));
  *((u32 *) (((u8 *) (*((u8 **) (work + 0x28)))) + 0x10)) = (u32) sprite;
  *((u16 *) (((u8 *) (*((u8 **) (work + 0x28)))) + 0x14)) = 0;
  attrs_1 = ((*((u16 *) sprite)) & 0xC00) | ((((*((s16 *) (work + 0x22))) << 6) + 0x200) | (((*((u16 *) (work + 0x22))) + 8) << 12));
  *((u16 *) sprite) = attrs_1;
  do { __base_gMainWorkspace = gMainWorkspace; } while (0);
  i = (*((u16 *) (__base_gMainWorkspace + 0x18C2))); *((u16 *) sprite) = attrs_1 | i;
  *((u32 *) (sprite + 0x1C)) = 0x8000000A;
  do { attrs_2 = ((u32) ((*((u8 *) (__base_gMainWorkspace + 0x1870))) + 1)) << 6; } while (0);
  *((u32 *) (sprite + 0x14)) = (*((u32 *) (work + 8))) - (((*((u32 *) ((gCameraState + 0x1278) + attrs_2))) + 0x8000) & 0xFFFF0000);
  *((u32 *) (sprite + 0x18)) = (*((u32 *) (work + 0xC))) - (((*((u32 *) ((gCameraState + 0x127C) + (((u32) ((*((u8 *) (__base_gMainWorkspace + 0x1870))) + 1)) << 6)))) + 0xFFFF8000) & 0xFFFF0000);
  *((u16 *) (gfxInit + 0x14)) = 0;
  *((u32 *) (gfxInit + 0x18)) = 0;
*((u32 *) (gfxInit + 0x50)) = 0;
  *((u16 *) (gfxInit + 0x24)) = 0;
  *((u32 *) (gfxInit + 0x2C)) = 0;
  *((u16 *) (gfxInit + 0x32)) = 0;
  *((u32 *) (gfxInit + 0x48)) = 0;
  *((u32 *) (gfxInit + 0x4C)) = (((u32) sub_08014938(*((u32 *) (work + 8)))) >> 31) & 0x8000;
  
  *((u32 *) (gfxInit + 0x54)) = 0x14000;
  *((u32 *) (gfxInit + 0x58)) = 0x1800;
  *((u32 *) (gfxInit + 0x5C)) = 0x280;
  sub_0801468C(sprite);
  sub_08011368(sprite, gfxInit, 0, 1);
  do { layer = sub_0805FB24(*((u32 *) (__base_gMainWorkspace + 0x1870)), 0xB1); } while (0);
  *((u32 *) (gfxInit + 0x34)) = (u32) layer;
  if (layer == NULL)
  {
    sub_080C31E0(entity, *((u32 *) (entity + 0x24)));
    return;
  }
  do { key = (u32) (__base_gMainWorkspace + 0x1870); } while (0);
  do
  {
    for (i = 0; ((i + 1) - 1) < 4; i++)
    {
      *((u16 *) (layer + 0x4C)) = *((u16 *) (work + 8));
      *((u16 *) (layer + 0x54)) = *((u16 *) (work + 0xC));
      *((u16 *) (layer + 0x5C)) = (u16) i;
      *((u32 *) (layer + 0x8C)) = key;
      *((u16 *) (layer + 0xAC)) = *((u16 *) (work + 0x1C));
    }

  }
  while (0);
  sub_08016664(entity, 0);
  gfxInit = (void *) (*((u16 *) (entity + 2))); *((u16 *) (entity + 2)) = (u32) gfxInit | 0x800;
  {
    u8 *p;
    p = (void *) ((((*((s16 *) (entity + 0x22))) * 2)) + (s32) entity);
    *((u8 *) (p + 0x19)) = 0;
  }
  startScriptStep(entity + 0x18, entity + 0x22, gScriptCmdCallbackTable[0]);
  {
    u8 *p;
    do { p = (void *) ((((*((s16 *) (entity + 0x22))) * 2)) + (s32) entity);
    if (1)
    {
      *((u8 *) (p + 0x19)) = (*((u8 *) (p + 0x19))) + 1;
    } } while (0);
  }
  {
    u8 *p;
    u32 off;
    p = (void *) (((((*((s16 *) (entity + 0x22))) * 2) + 0x18)) + (s32) entity);
    off = *((u8 *) p);
    sub_080C31E0(entity, *((u32 *) ((work + 0x14) + (off * 4))));
  }
  return;
}

