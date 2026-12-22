

extern s32 isPointInActiveCameraBounds(s32, s32, s32, s32, s32, s32);
extern s32 probeEntityCollision(s32, s32, s32, s32, u16, struct TilemapCollision *);
extern void sub_08012870(s32, s32, s32, s32, s32, s32, struct TilemapCollision *);
extern void resolveTilemapCollision(s32, s32, s32, s32, struct TilemapCollision *);
extern s32 getTileTerrain(s32, s32, s32);
extern u8 gTilemapPages[];
extern u8 gLiveMapIndex[];
extern u16 gTileTerrainFlags[];

void executeMoveCommand(u8 *q, s32 dx, s32 dy)
{
  u16 out;
  s32 vx;
  s32 rem;
  s32 terrain;
  struct TilemapCollision probe;
  struct TilemapCollision coll;
  out = 0;
  if (((*(u16 *)(q + 0x04)) & 1) != 0)
  {
    *(s32 *)(q + 0x08) = *(s32 *)(q + 0x08) + *(s32 *)(q + 0x10);
    *(s32 *)(q + 0x0C) = ((*(s32 *)(q + 0x0C))) + ((*(s32 *)(q + 0x14)));
    *(s32 *)(q + 0x14) = *(s32 *)(q + 0x14) + dx;
    return;
  }
  if (isPointInActiveCameraBounds(*(s32 *)(q + 0x08), *(s32 *)(q + 0x0C), 0xFFFFFF00, 0x100, 0xFFFFFF00, 0x100) == 0) return;
  if (!((((*(u16 *)(q + 0x04)) & 2) == 0) && ((rem = *(s32 *)(q + 0x14)) >= 0) && ((*(u16 *)(q + 0x02) & 4) != 0) && (((*(u16 *)(q + 0x04)) & 4) == 0)))
  {
    vx = *(s32 *)(q + 0x10);
    *(s32 *)(q + 0x14) = rem + dx;
    if (((*(u16 *)(q + 0x04)) & 0x10) != 0)
    {
      if (probeEntityCollision(*(s32 *)(q + 0x08), *(s32 *)(q + 0x0C), vx, rem, *(u16 *)(q + 0x06), &probe) == 1)
      {
        vx = vx + probe.x;
        rem = rem + probe.y;
        do {
            if ((probe.flags & 0x100) != 0) out = (u16)(out | 0x100);
        } while (0);
        if ((probe.flags & 6) != 0) out = (u16)(out | 0x200);
        if ((probe.flags & 8) != 0) out = (u16)(out | 0x400);
      }
    }
    if (dy != 0)
    {
      if (probeEntityCollision(*(s32 *)(q + 0x08), *(s32 *)(q + 0x0C) - dy, vx, rem, ((u16)(*(u16 *)(q + 0x06) | 0x100)), &probe) == 1)
      {
        if ((probe.flags & 0x0E) != 0)
        {
          vx = vx + probe.x;
          rem = rem + probe.y;
          if ((probe.flags & 6) != 0) out = (u16)(out | 0x200);
          if ((probe.flags & 8) != 0) out = (u16)(out | 0x400);
        }
      }
    }
    if (rem >= 0)
    {
      terrain = getTileTerrain((s32)(gTilemapPages + (gLiveMapIndex[0] << 6)), *(s32 *)(q + 0x08), *(s32 *)(q + 0x0C));
      if ((gTileTerrainFlags[(u16)terrain] & 4) == 0)
      {
        do { terrain = getTileTerrain((s32)(gTilemapPages + (gLiveMapIndex[0] << 6)), *(s32 *)(q + 0x08) + vx, *(s32 *)(q + 0x0C));
        if ((gTileTerrainFlags[(u16)terrain] & 4) == 0)
        {
          if (((*(u16 *)(q + 0x04)) & 4) != 0) sub_08012870(*(s32 *)(q + 0x08), *(s32 *)(q + 0x0C), vx, rem, dy, 0x0A, &coll);
          else sub_08012870(*(s32 *)(q + 0x08), *(s32 *)(q + 0x0C), vx, rem, dy, 0x0E, &coll);
          if ((out & 0x100) != 0) *(s32 *)(q + 0x14) = 0;
          *(s32 *)(q + 0x08) = coll.x;
          *(s32 *)(q + 0x0C) = coll.y;
          *(u16 *)(q + 0x02) = out;
          out = (u16)(out | coll.flags);
          return;
        } } while (0);
      }
    }
    sub_08012870(*(s32 *)(q + 0x08), *(s32 *)(q + 0x0C), vx, rem, dy, 0x0A, &coll);
    if ((out & 0x100) != 0) *(s32 *)(q + 0x14) = 0;
    *(s32 *)(q + 0x08) = coll.x;
    *(s32 *)(q + 0x0C) = coll.y;
    *(u16 *)(q + 0x02) = out;
    out = (u16)(out | coll.flags);
    return;
  }
  out = 0;
  *(s32 *)(q + 0x14) = 0;
  if (((*(u16 *)(q + 0x04)) & 0x10) != 0)
  {
    if (probeEntityCollision(*(s32 *)(q + 0x08), *(s32 *)(q + 0x0C), rem, 0, *(u16 *)(q + 0x06), &probe) == 1)
    {
      if ((probe.flags & 6) != 0) out = (u16)(out | 0x200);
      if ((probe.flags & 8) != 0) out = (u16)(out | 0x400);
    }
  }
  if (dy != 0)
  {
    if (probeEntityCollision(*(s32 *)(q + 0x08), *(s32 *)(q + 0x0C), rem, dy, ((u16)(*(u16 *)(q + 0x06) | 0x100)), &probe) == 1)
    {
      if ((probe.flags & 6) != 0)
      {
        rem = rem + probe.x;
        out = (u16)(out | 0x200);
      }
      if ((probe.flags & 8) != 0) out = (u16)(out | 0x400);
    }
  }
  do { do { do { resolveTilemapCollision(*(s32 *)(q + 0x08), *(s32 *)(q + 0x0C), rem, dy, &coll); } while (0); } while (0); } while (0);
  if (((coll.flags & 2) != 0) && (((*(u16 *)(q + 0x04)) & 8) == 0))
  {
    rem = rem - coll.x + *(s32 *)(q + 0x08);
    do { do { do { do { do { sub_08012870(*(s32 *)(q + 0x08), *(s32 *)(q + 0x0C), rem, 0xF8 << 13, dy, 0x0A, &coll); } while (0); } while (0); } while (0); } while (0); } while (0);
    *(s32 *)(q + 0x08) = coll.x;
    *(s32 *)(q + 0x0C) = coll.y;
    *(u16 *)(q + 0x02) = (u16)(out | coll.flags);
  }
  else
  {
    do { *(u16 *)(q + 0x02) = (u16)(out | coll.flags | 4);
    *(s32 *)(q + 0x08) = coll.x; } while (0);
    *(s32 *)(q + 0x0C) = coll.y;
  }
  return;
}



