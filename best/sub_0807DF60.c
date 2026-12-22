s32 applyAreaSpecialBehavior(void *, void *, void *);
void sub_080C31E0(void *, s32);
s32 stepDelayTimer(void *, s32);
void setSpriteScreenPosition(void *, void *);
void *spawnVariant2Effect(s32, s32, u16);
u8 turnHeadingToward(void *, s32, s32, void *);
void setDirectionVector(void *, u8);
void sub_080168C4(void);
void *sub_080168F8(void);
struct S_02025FF0
{
  u8 pad0[0x1728];
  s32 field1728;
  u8 pad1[0xC];
  u16 field1738;
};
extern struct S_02025FF0 gMainWorkspace;

extern u8 gGameStatus[];
extern u8 gRoomCounterAdjustTable[];
typedef struct
{
    s32 m0;
    s32 m4;
} Row_D_080E5054;
typedef struct
{
    Row_D_080E5054 r[1];
} Rows_D_080E5054;
extern Rows_D_080E5054 D_080E5054;
void sub_0807DF60(void *self)
{
    s32 dy;
    s32 vy;
  register u8 *s = (u8 *) self;
  register u8 *comp = *((u8 **) (s + 0x6C));
  register u8 *ctx = comp + 4;
  register s32 stateObj = *((s32 *) (s + 0x38));
  s32 action = applyAreaSpecialBehavior(self, (void *) stateObj, ctx);
  if (action != 0)
  {
    return;
  }
  *((s32 *) (ctx + 0x10)) = (*((s32 *) (ctx + 0x10))) + 1;
  if ((*((s32 *) (ctx + 0x4c))) != 0)
  {
    do
    {
      if ((*((u8 *) ((*((u8 **) (ctx + 0x4c))) + 1))) == (*((u8 *) (comp + 0x54))))
      {
        return;
      }
    }
    while (0);
    *((s32 *) (ctx + 0x4c)) = 0;
  }
  {
    s32 idx = (*((s32 *)(ctx + 0x10)) >> 7) & 0xF;
    s32 deltaX = D_080E5054.r[idx].m0;
    s32 deltaY = D_080E5054.r[idx].m4;
    u8 *workspace = (u8 *)&gMainWorkspace;
    s32 targetY = *((s32 *)(workspace + 0x172c));
    s32 flags = *((u16 *)(workspace + 0x1738));
    s32 targetX = *((s32 *)(workspace + 0x1728));
    s32 y = *((s32 *)(ctx + 4));
    s32 x = *((s32 *)ctx);
    s32 range, dx;
    do { if (flags & 0x10) {
do {
      targetY -= deltaY;
      targetX -= deltaX;
} while (0);
} else {
      targetX += deltaX;
      targetY += deltaY;
    }
    do { turnHeadingToward(ctx, targetX, targetY, ctx + 0x40); } while (0);
    range = *((s32 *)(ctx + 0x40)) << 6;
    dx = targetX - x;
    do {
        if (dx < 0) dx = -dx;
    } while (0);
    dy = targetY - y;
    if (dy < 0) dy = -dy;
    if (dx > range)
      *((s32 *)(ctx + 0x40)) = (dx - range) << 8;
    else if (dy > range)
      *((s32 *)(ctx + 0x40)) = (dy - range) << 8;
    setDirectionVector(ctx, *((u8 *)(ctx + 0x44)));
    range = *((s32 *)(ctx + 0x40)) >> 8; } while (0);
    dy = *((s32 *)(ctx + 0xC));
    *((s32 *)ctx) = x + ((range * (*((s32 *)(ctx + 8)))) >> 8);
    *((s32 *)(ctx + 4)) = y + ((range * dy) >> 8);
  }
  {
    u8 *owner = *((u8 **)(ctx + 0x2c));
    if ((*((u16 *)(owner + 0x14)) & 1) != 0 &&
        (*((u16 *)(owner + 0x14)) & 2) == 0)
    {
      u8 *base = gGameStatus;
      s32 offA = 0xB3;
      s32 offB = 0xC1;
      
      s32 yIndex, xOffset;
      offA <<= 2;
      if (offA == 0) offA = 0;
      dy = *((s32 *)(base + offA));
      offB <<= 2;
      if (offB == 0) offB = 0;
      dy = *((u8 *)(base + offB)) - 1;
      xOffset = ((dy << 1) + dy) << 2;
      yIndex = *((u8 *)(base + offB + 1)) - 1;
      yIndex = ((yIndex << 4) - yIndex) << 3;
      dy -= *((s32 *)(gRoomCounterAdjustTable + 4 + yIndex + xOffset));
      *((s32 *)(base + offA)) = dy;
    }
  }
  {
    u8 *node;
    u8 *owner;
    u8 *eventPtr;
    if (*((s32 *)(ctx + 0x4c)) == 0)
    {
      sub_080168C4();
      eventPtr = ctx + 0x50;
      node = (u8 *)sub_080168F8();
      if (node != 0)
      {
        owner = *((u8 **)(ctx + 0x2c));
        if (*((u8 **)(node + 8)) == owner)
        {
          *((u8 **)(ctx + 0x4c)) = node;
          *eventPtr = node[1];
        }
      }
    }
    owner = *((u8 **)(ctx + 0x2c));
    *((u16 *)(owner + 0x14)) = 0;
    *((u16 *)stateObj) = *((u16 *)((u8 *)&gMainWorkspace + 0x18c2));
    if (*((u16 *)((u8 *)&gMainWorkspace + 0x1738)) & 0x10)
      *((u16 *)(stateObj + 2)) |= 0x10;
  }
  stepDelayTimer(ctx + 0x1c, stateObj);
  setSpriteScreenPosition((void *)stateObj, ctx);
  if (*((u8 *)((u8 *)&gMainWorkspace + 0x14ed)) != 0x86)
  {
    spawnVariant2Effect(*((s32 *)ctx), *((s32 *)(ctx + 4)), 0);
    sub_080C31E0(self, *((s32 *)((u8 *)stateObj + 0x24)));
  }
}

