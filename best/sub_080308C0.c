extern void *allocSpriteObject(void);
extern s32 allocWorkSlot(u8 *, s32);
extern s32 findKindIndex(s32);
extern void initSpriteGraphics(u8 *, u8 *, s32);
extern void *allocEffectPart(void);
extern u32 scaleByRandom(u32);
extern void _call_via_r1(u8 *, s32);
extern void invokeScriptStep(u8 *, u8 *, s32);
extern u8 gSpriteKindTable[];
extern u16 gSpriteAnimDataTable[];
extern u16 gSpriteAffineParams[];
extern u8 gMainWorkspace[];
extern u8 gCameraState[];
struct KindEnt20
{
  s16 f0;
  u8 _2[2];
  s16 f4;
  u8 _6[0x14 - 6];
};
void sub_080308C0(u8 *thread)
{
  u8 *__base_gMainWorkspace;
  u8 *refHolder;
  u8 *sprite;
  u8 *work;
  u8 *anim;
  u8 *kindTable;
  u8 *layer;
  u8 *animPos;
  u8 *camera;
  u8 *affine;
  s32 zero;
  u32 attrs;
  s16 kind;
  volatile short kind_2;
  
  u32 sep_addr;
  u32 addr_b1;
  u32 addr_b1_entry;
  addr_b1_entry = thread + 0xAC;
  refHolder = *((u8 **) addr_b1_entry);
  sprite = allocSpriteObject();
  if (sprite == 0)
  {
    _call_via_r1(thread, *((s32 *) (thread + 0x24)));
    return;
  }
  *((u8 **) (thread + 0x38)) = sprite;
  allocWorkSlot(thread, 0);
  work = *((u8 **) (thread + 0x3C));
  if (work == 0)
  {
    _call_via_r1(thread, *((s32 *) (thread + 0x24)));
    return;
  }
  anim = (void *) ((0x34) + (s32) work);
  *((u32 *) (work + 0x24)) = *((u32 *) (thread + 0x24));
  *((u32 *) (thread + 0x24)) = 0x08030F55;
  switch (*((s16 *) ((*((u8 **) (refHolder + 4))) + 4)))
  {
    case 0xD7:
      kind = 0xB;
      break;

    case 0xD8:
      kind_2 = 0xC;
      break;

    default:
      goto skip_kind;

  }

  *((s16 *) (work + 0x1C)) = kind;
  skip_kind:
  kindTable = gSpriteKindTable;

  *((s32 *) (work + 0x18)) = ((struct KindEnt20 *) (kindTable + (kind * 0x14)))->f4;
  *((u32 *) (work + 8)) = (u32) ((*((s16 *) (*((u8 **) (refHolder + 4))))) << 16);
  *((u32 *) (work + 0xC)) = (u32) ((*((s16 *) ((*((u8 **) (refHolder + 4))) + 2))) << 16);
  (void) (&zero);
  zero = 0;
  *((s16 *) (work + 0x22)) = (s16) findKindIndex(*((s16 *) (work + 0x1C)));
  if ((findKindIndex(*((s16 *) (work + 0x1C))) << 16) < 0)
  {
    _call_via_r1(thread, *((s32 *) (thread + 0x24)));
    return;
  }
  do
  {
    do
    {
      do
      {
        do
        {
          initSpriteGraphics(sprite, anim, ((s32) gSpriteAnimDataTable) + (kind * 0xC));
        }
        while (0);
      }
      while (0);
    }
    while (0);
  }
  while (0);
  if ((*((u8 **) (work + 0x28)) = allocEffectPart()) == 0)
  {
    _call_via_r1(thread, *((s32 *) (thread + 0x24)));
    return;
  }
  *((u8 *) ((*((u8 **) (work + 0x28))) + 1)) = 0;
  *((u8 *) ((*((u8 **) (work + 0x28))) + 2)) = 8;
  *((u8 *) ((*((u8 **) (work + 0x28))) + 3)) = 1;
  *((u16 *) ((*((u8 **) (work + 0x28))) + 4)) = *((u16 *) (kindTable + ((*((s16 *) (work + 0x1C))) * 0x14)));
  affine = gSpriteAffineParams;
  *((u16 *) ((*((u8 **) (work + 0x28))) + 6)) = *((u16 *) (affine + 0));
  *((u16 *) ((*((u8 **) (work + 0x28))) + 8)) = *((u16 *) (affine + 2));
  *((u16 *) ((*((u8 **) (work + 0x28))) + 0xA)) = *((u16 *) (affine + 4));
  *((u16 *) ((*((u8 **) (work + 0x28))) + 0xC)) = *((u16 *) (affine + 6));
  *((u16 *) ((*((u8 **) (work + 0x28))) + 0xE)) = *((u16 *) ((kindTable + ((*((s16 *) (work + 0x1C))) * 0x14)) + 4));
  *((u32 *) ((*((u8 **) (work + 0x28))) + 0x10)) = (u32) sprite;
  *((u16 *) ((*((u8 **) (work + 0x28))) + 0x14)) = (u16) zero;
  addr_b1_entry = (*((u16 *) sprite)) & 0xC00; attrs = addr_b1_entry | ((((*((s16 *) (work + 0x22))) << 6) + 0x200) | (((*((u16 *) (work + 0x22))) + 8) << 12));
  *((u16 *) sprite) = attrs;
  __base_gMainWorkspace = gMainWorkspace;
  *((u16 *) sprite) = attrs | (*((u16 *) (__base_gMainWorkspace + 0x18C2)));
  *((u32 *) (sprite + 0x1C)) = 0x8000000A;
  do
  {
    camera = gCameraState;
  }
  while (0);
  addr_b1_entry = (u32) camera; sep_addr = (0x1278 + ((((u32) (*((u8 *) (__base_gMainWorkspace + 0x18A8)))) + 4) * 0x40)) + addr_b1_entry; addr_b1_entry = sep_addr; sep_addr = 0;
  *((u32 *) (sprite + 0x14)) = (*((u32 *) (work + 8))) - (((*((u32 *) addr_b1_entry)) + 0x8000) & 0xFFFF0000);
  addr_b1 = (0x127C + ((((u32) (*((u8 *) (__base_gMainWorkspace + 0x18A8)))) + 4) * 0x40)) + ((u32) camera);
  *((u32 *) (sprite + 0x18)) = (*((u32 *) (work + 0xC))) - (((*((u32 *) addr_b1)) + 0xFFFF8000) & 0xFFFF0000);
  animPos = (void *) ((0x14) + (s32) anim);
  {
    layer = (void *) (*((s16 *) (work + 0x22))); addr_b1_entry = ((u32) layer) ^ 0xB;
    *((u16 *) (anim + 0x14)) = (u16) ((addr_b1_entry | (-addr_b1_entry)) >> 31);
  }
  *((u16 *) (animPos + 2)) = zero;
  *((u16 *) (animPos + 8)) = zero;
  *((u16 *) (animPos + 4)) = (u16) (scaleByRandom(0x3D) + 0x78);
  *((u32 *) (animPos + 0xC)) = *((u32 *) (work + 8));
  *((u32 *) (animPos + 0x10)) = *((u32 *) (work + 0xC));
  if ((*((u8 **) (animPos + 0x14)) = allocEffectPart()) == 0)
  {
    _call_via_r1(thread, *((s32 *) (thread + 0x24)));
    return;
  }
  *((u8 *) ((*((u8 **) (animPos + 0x14))) + 1)) = 0;
  *((u8 *) ((*((u8 **) (animPos + 0x14))) + 2)) = 8;
  *((u8 *) ((*((u8 **) (animPos + 0x14))) + 3)) = 1;
  *((u16 *) ((*((u8 **) (animPos + 0x14))) + 4)) = *((u16 *) (((u8 *) 0x080CBDD0) + ((*((s16 *) (work + 0x1C))) * 0x14)));
  *((u16 *) ((*((u8 **) (animPos + 0x14))) + 6)) = *((u16 *) (affine + 8));
  *((u16 *) ((*((u8 **) (animPos + 0x14))) + 8)) = *((u16 *) (affine + 0xA));
  *((u16 *) ((*((u8 **) (animPos + 0x14))) + 0xA)) = *((u16 *) (affine + 0xC));
  *((u16 *) ((*((u8 **) (animPos + 0x14))) + 0xC)) = *((u16 *) (affine + 0xE));
  *((u16 *) ((*((u8 **) (animPos + 0x14))) + 0xE)) = *((u16 *) ((((u8 *) 0x080CBDD0) + ((*((s16 *) (work + 0x1C))) * 0x14)) + 4));
  *((u32 *) ((*((u8 **) (animPos + 0x14))) + 0x10)) = (u32) sprite;
  *((u16 *) ((*((u8 **) (animPos + 0x14))) + 0x14)) = zero;
  *((u16 *) (thread + 2)) |= 0x1000;
  *((u16 *) (work + 4)) = 8;
  *((u32 *) (work + 0x14)) = 0x08671BB0;
  invokeScriptStep(thread + 0x18, thread + 0x22, *((s32 *) 0x08671BB0));
  *((u8 *) ((thread + ((*((s16 *) (thread + 0x22))) * 2)) + 0x19)) += 1;
  {
    u8 *stepByte;
    addr_b1 = thread + 0x22;
    stepByte = (void *) (((((*((s16 *) addr_b1)) * 2) + 0x18)) + (s32) thread);
    _call_via_r1(thread, *((s32 *) ((*((u32 *) (thread + 0x14))) + ((*stepByte) * 4))));
  }
  return;
  _call_via_r1(thread, *((s32 *) (thread + 0x24)));

}

