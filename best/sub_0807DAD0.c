#define SUBPTR ( *(u8 * volatile *)((u8 *)m + 0x2C) )
struct MWS
{
  u8 _0[0x1510];
  u8 flag;
  u8 _1[0x1728 - 0x1511];
  s32 coordX;
};
extern struct MWS gMainWorkspace;
extern u8 gGameStatus[];
extern s32 gScriptCmdCallbackTable[];
void *allocEffectPart(void);
void cleanupFailedEffectSpawn(void *a);
u16 scalePercentSaturate16(u16 a, u16 b);
void startEffectTimer(void *a, s32 b, void *c);
void sub_080C31E0(void *a, void *b);
void startScriptStep(void *a, void *b, s32 c);
void sub_0807DAD0(void *entity)
{
  s32 sum;
  u8 *base = *((u8 **) (((u8 *) entity) + 0x6C));
  u8 *target = *((u8 **) (((u8 *) entity) + 0x38));
  u8 *m = base + 4;
  u8 *gs = gGameStatus;
  struct MWS *gws;
  u8 *a;
  s32 coord;
  u8 **temp;
  a = (u8 *) allocEffectPart();
  *((u8 **) (m + 0x2C)) = a;
  if (a == 0)
  {
    cleanupFailedEffectSpawn(entity);
    return;
  }
  *((s32 *) (m + 0x30)) = 0;
  *((s32 *) (m + 0x34)) = 0;
  *((s32 *) (m + 0x38)) = 0;
  *((s32 *) (m + 0x3C)) = 0;
  gws = &gMainWorkspace;
  a[1] = gws->flag & 1;
  SUBPTR[2] = 2;
  SUBPTR[3] = 8;
  *((u16 *) (SUBPTR + 4)) = gs[0x304];
  *((u16 *) (SUBPTR + 6)) = 3;
  *((u16 *) (SUBPTR + 8)) = 3;
  *((u16 *) (SUBPTR + 0xA)) = 0;
  *((u16 *) (SUBPTR + 0xC)) = 0;
  *((u16 *) (SUBPTR + 0xE)) = scalePercentSaturate16(*((u16 *) (gs + 0x2E2)), 0x4D);
  *((u16 *) (SUBPTR + 0x16)) = 0x1E;
  *((u16 *) (SUBPTR + 0x18)) = 0x63;
  *((void **) (SUBPTR + 0x10)) = target;
  *((void **) (m + 0x18)) = *((void **) (((u8 *) entity) + 0x24));
  *((void **) (((u8 *) entity) + 0x24)) = (void *) 0x0808449D;
 do { *((void **) (target + 0x24)) = (void *) 0x084E6478; startEffectTimer(base + 0x20, 0, (void *) 0x084E64E8); *((s32 *) (base + 4)) = *((s32 *) (((u8 *) entity) + 0x7C)); *((s32 *) (m + 4)) = *((s32 *) (((u8 *) entity) + 0x8C)); coord = *((s32 *) (base + 4)); } while (0);
  if (coord > gws->coordX)
  {
    sum = m + 8;
    *((u16 *) (target + 2)) |= 0x10;
    *((s32 *) ((*((u8 **) (((u8 *) entity) + 0x6C))) + 4)) = coord + ((s32) 0xFFFA0000);
    *((s32 *) sum) = (s32) 0xFFFE0000;
      do { *((s32 *) (m + 4)) += 0x40000; } while (0);
  }
  else
  {
    *((u16 *) (target + 2)) &= 0xFFEF;
    *((s32 *) ((*((u8 **) (((u8 *) entity) + 0x6C))) + 4)) = coord + 0x60000;
    *((s32 *) (m + 8)) = 0x20000;
      do { *((s32 *) (m + 4)) += 0x40000; } while (0);
  }
  *((s32 *) (m + 0xC)) = 0;
  *((u8 *) ((((u8 *) entity) + ((*((s16 *) (((u8 *) entity) + 0x22))) * 2)) + 0x19)) = 0;
  {
    s32 *wp = gScriptCmdCallbackTable;
    u8 * volatile sp[2];
    s16 idx;
    void *tbl;
    sp[0] = ((u8 *) entity) + 0x18;
    do
    {
      do
      {
        startScriptStep(sp[0], ((u8 *) entity) + 0x22, *wp);
      }
      while (0);
    }
    while (0);
    idx = *((s16 *) (((u8 *) entity) + 0x22));
    *((u8 *) ((((u8 *) entity) + (idx * 2)) + 0x19)) += 1;
    do
    {
      do
      {
        sub_080C31E0(entity, *((void **) ((*((void **) (((u8 *) m) + 0x14))) + ((*((u8 *) (sp[0] + (((*((s16 *) (((u8 *) entity) + 0x22))) << 1))))) * 4))));
      }
      while (0);
    }
    while (0);
  }
}
