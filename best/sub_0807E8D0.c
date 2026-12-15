extern void sub_08003740(void *);
extern u16 sub_08007DD8(s32, s32);
extern void sub_0806D2F8(void *, u16 *);
extern s32 sub_0806D518(void *, u16 *, void *);
extern void sub_0806D588(u16 *, void *);
extern void sub_080722E0(void *, u8);
extern void sub_08072334(void *, s32, s32, void *);
extern void *sub_0808DBF8(s32, s32, u16);
extern void sub_080C31E0(void *, s32);
extern u8 gTilemapPages[];
extern u8 gMainWorkspace[];
void sub_0807E8D0(u8 *arg0)
{
  u8 *self;
  u8 *base;
  u8 *actor;
  u8 *actorAlias;
  u16 *sprite;
  s32 value;
  s32 value_b1;
  s32 x;
  s32 y;
  s32 newX;
  s32 delta;
  u16 terrain;
  u8 *workspace;
  u8 *tilePtr;
  u8 *temp;
  self = arg0;
  temp = *((u8 **) (self + 0x6C));
  base = temp;
  actor = base + 4;
  sprite = *((u16 **) (((u8 *) arg0) + 0x38));
  actorAlias = actor;
  if (sub_0806D518(arg0, sprite, actorAlias) != 0)
  {
    return;
  }
  value = *((s32 *) (actorAlias + 0x48));
  if ((value <= 0xFF) && ((*((u8 *) ((*((u8 **) (actorAlias + 0x4C))) + 1))) != (*((u8 *) (actorAlias + 0x50)))))
  {
    *((s32 *) (actorAlias + 0x48)) = value + 0x100;
  }
  value_b1 = *((s32 *) (actor + 0x48));
  /*__repair_loop_weight*/do { value_b1++; } while (0);
  *((s32 *) (actor + 0x48)) = value_b1;
  if (value_b1 <= 0xFF)
  {
    tilePtr = *((u8 **) (actor + 0x4C));
    sub_08072334(actorAlias, *((s32 *) (tilePtr + 0xC)), *((s32 *) (tilePtr + 0x10)), actor + 0x40);
  }
  sub_080722E0(actorAlias, *((u8 *) (actor + 0x44)));
  delta = (*((s32 *) (actor + 0x40))) >> 8;
  x = *((s32 *) (actorAlias + 8));
  x *= delta;
  if (x < 0)
  {
    do { x += 0xFF; } while (0);
  }
  x >>= 8;
  delta = (*((s32 *) (actorAlias + 0))); newX = delta + x;
  *((s32 *) (actorAlias + 0)) = newX;
  delta = (*((s32 *) (actor + 0x40))) >> 8;
  y = *((s32 *) (actorAlias + 0xC));
  y *= delta;
  if (y < 0)
  {
    do { y += 0xFF; } while (0);
  }
  y >>= 8;
  value = (*((s32 *) (actorAlias + 4))); delta = value + y;
  *((s32 *) (actorAlias + 4)) = delta;
  if (((((*((u16 *) ((*((u8 **) (actor + 0x2C))) + 0x14))) & 1) != 0) && (((*((u16 *) ((*((u8 **) (actor + 0x2C))) + 0x14))) & 2) == 0)) || ((workspace = gMainWorkspace, terrain = (u16) sub_08007DD8(((*((u8 *) (workspace + 0x18A8))) << 6) + ((s32) gTilemapPages), newX), terrain != 0)))
  {
    sub_0808DBF8(*((s32 *) (actorAlias + 0)), *((s32 *) (actorAlias + 4)), 0);
    goto cleanup;
  }
  *((u16 *) ((*((u8 **) (actor + 0x2C))) + 0x14)) = terrain;
  *sprite = *((u16 *) (workspace + 0x18C2));
  sub_08003740(actor + 0x1C);
  sub_0806D588(sprite, actorAlias);
  if (((*((u8 *) (workspace + 0x173A))) == 0x1C) || (((*((u8 *) (workspace + 0x14ED))) == 0) && ((*((u32 *) (workspace + 0x10))) != 0)))
  {
 do { cleanup: sub_080C31E0(arg0, *((s32 *) (((u8 *) arg0) + 0x24))); } while (0);
    return;
  }
  sub_0806D2F8(arg0, sprite);
}
