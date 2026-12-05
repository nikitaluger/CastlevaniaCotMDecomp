extern s32 isSaveSlotValid(u8);
extern void playSoundAndLoadTiles(u16, u16, s32);
extern void sub_0800BDBC(const void *, void *, s32);
extern void drawDecimal(s32, s32, s16 *);
extern void drawPaddedDecimal(s32, s32, s32, s16 *);
extern u32 formatPlayTime(u32);
extern s32 divideInt(s32, s32);
extern s32 moduloInt(s32, s32);
extern void postVramFill(s32, s32, s32, s32, s32);
extern void postDisplaySprite(s32, const void *, s32, s32, s32);
extern u8 gGameStatus[];
extern u16 D_02023132;
extern u8 D_080CAAC6[];
extern u8 D_080CAADE[];
extern u16 D_080CAAF6[];
extern u8 D_080CAB14[];
extern const void *D_0866CC04[];
extern const void *D_0863C084;
typedef struct
{
    u8 m0[1];
    u8 m1[1];
    u8 m2[2];
    u8 m4[1];
    u8 m5[16];
} View_D_080CAADE;
void redrawMenuEntry(s32 arg0, u8 arg1, void *arg2)
{
  s32 playSoundAndLoadTiles_index_stage;
    int arg1_flag;
  int new_var;
  vu32 *dma;
  u16 sp4;
  s16 sp10 = 0;
  void *spC = gGameStatus;
  u32 off;
  u32 t;
  u32 vramBase;
  
  u32 a, b, c, d, f;
  u32 temp;
  u32 temp2;
  u32 temp3;
    u32 __repair_temp4_1;
  s32 temp4_1;
  
  u32 temp6;
  u32 temp5;
  t = 2;
  do { arg1_flag = arg1 == t; } while (0);
  if (arg1_flag)
    sp10 = 1;
  sp4 = 0;
  dma = (vu32 *)0x040000D4; do { } while (0);
  dma[0] = (u32)&sp4;
  __repair_temp4_1 = (D_02023132 & 0xC);
  temp5 = __repair_temp4_1 * 0x1000;
  temp = (u32)arg1 * 8;
  temp = temp;
  t = *(u16 *)(D_080CAAC6 + temp);
  temp4_1 = ((t + 0x100) << 5); temp2 = temp5 + temp4_1;
  vramBase = 0x06000000;
  dma[1] = temp2 + vramBase;
  dma[2] = 0x81000500;
  (void)dma[2];
  sp4 = 0;
  dma[0] = (u32)&sp4;
  temp3 = ((D_02023132 & 0x1F00) << 3) + vramBase;
  a = (u32)((View_D_080CAADE *) D_080CAADE)->m1[temp] << 6;
  b = ((View_D_080CAADE *) D_080CAADE)->m0[temp];
  dma[1] = temp3 + (a + (b - 1) * 2);
  dma[2] = 0x81000002;
  (void)dma[2];
  sp4 = 0;
  dma[0] = (u32)&sp4;
  __repair_temp4_1 = temp + 3;
  c = (u32)((View_D_080CAADE *) D_080CAADE)->m0[__repair_temp4_1] << 6;
  d = ((View_D_080CAADE *) D_080CAADE)->m2[temp];
  temp6 = d * 2;
  dma[1] = (((D_02023132 & 0x1F00) << 3) + vramBase) + c + temp6;
  dma[2] = 0x81000001;
  (void)dma[2];
  sp4 = 0;
  dma[0] = (u32)&sp4;
  dma[1] = (((D_02023132 & 0x1F00) << 3) + vramBase) + c + (d - 4) * 2;
  dma[2] = 0x81000003;
  (void)dma[2];
  sp4 = 0;
  dma[0] = (u32)&sp4;
  temp6 = (u32)((View_D_080CAADE *) D_080CAADE)->m5[temp] << 6;
  f = ((View_D_080CAADE *) D_080CAADE)->m4[temp];
  dma[1] = (((D_02023132 & 0x1F00) << 3) + vramBase) + temp6 + (f - 1) * 2;
  dma[2] = 0x81000002;
  (void)dma[2];
  sp4 = 0;
  dma[0] = (u32)&sp4;
  dma[1] = (((D_02023132 & 0x1F00) << 3) + vramBase) + temp6 + (f - 4) * 2;
  dma[2] = 0x81000002;
  (void)dma[2];
  sp4 = 0;
  dma[0] = (u32)&sp4;
  dma[1] = (((D_02023132 & 0x1F00) << 3) + vramBase) + temp6 + (f - 7) * 2;
  dma[2] = 0x81000002;
  (void)dma[2];
  temp4_1 = (s8)arg0;
  if (isSaveSlotValid(arg0) == 0 || temp4_1 < 0)
  {
    do { sub_0800BDBC(D_080CAB14, ((u8 *)arg2) + (sp10 * 0x300), (vramBase + ((D_02023132 & 0xC) << 12)) + (((u32)t) << 5)); } while (0);
    new_var = 0x10;
    if (temp4_1 >= 0)
      playSoundAndLoadTiles((((u8 *)arg2)[0x635] == 1) ? 0x81DF : 0x81DE, *((u16 *)((D_080CAAC6 + temp) + 2)), 0x300);
    else
      postVramFill(1, 0, (vramBase + ((D_02023132 & 0xC) << 12)) + (((u32)(*((u16 *)((D_080CAAC6 + temp) + 2)))) << 5), 0x300, new_var);
    postVramFill(1, 0, (vramBase + ((D_02023132 & 0xC) << 12)) + (((u32)(*((u16 *)((D_080CAAC6 + temp) + 4)))) << 5), 0x1A0, new_var);
    postVramFill(1, 0, (vramBase + ((D_02023132 & 0xC) << 12)) + (((u32)(*((u16 *)((D_080CAAC6 + ((u32)arg1 * 8)) + 6)))) << 5), 0x120, new_var);
  }
  else
  {
    playSoundAndLoadTiles_index_stage = *((u8 *)(((u8 *)spC) + 0x94));
    playSoundAndLoadTiles((*(u16 *)((playSoundAndLoadTiles_index_stage << 1) + (u8 *)D_080CAAF6)), *((u16 *)((D_080CAAC6 + temp) + 2)), 0x300);
    postDisplaySprite(1, D_0866CC04[*((s16 *)(((u8 *)spC) + 0x8C))], (vramBase + ((D_02023132 & 0xC) << 12)) + (((u32)(*((u16 *)((D_080CAAC6 + temp) + 4)))) << 5), 0x1A0, 0x10);
    postDisplaySprite(1, (const void *)D_0863C084, (vramBase + ((D_02023132 & 0xC) << 12)) + (((u32)(*((u16 *)((D_080CAAC6 + temp) + 6)))) << 5), 0x120, 0x10);
    drawDecimal(*((s16 *)(((u8 *)spC) + 0x2FC)), 0x5157, ((((D_02023132 & 0x1F00) << 3) + vramBase) + a) + (b * 2));
    {
      s32 w = divideInt((*((u16 *)(((u8 *)spC) + 0xAC))) * 1000, 0x3D4);
      drawDecimal(moduloInt(w, 10), 0x5157, ((((D_02023132 & 0x1F00) << 3) + vramBase) + c) + (d * 2));
      drawDecimal(divideInt(w, 10), 0x5157, ((((D_02023132 & 0x1F00) << 3) + vramBase) + c) + ((d - 2) * 2));
      {
        u32 z = formatPlayTime(*((u32 *)(((u8 *)spC) + 0x90)));
        drawDecimal((z >> 16) & 0xFF, 0x5157, ((((D_02023132 & 0x1F00) << 3) + vramBase) + temp6) + ((f - 6) * 2));
        drawPaddedDecimal((z >> 8) & 0xFF, 2, 0x5157, ((((D_02023132 & 0x1F00) << 3) + vramBase) + temp6) + ((f - 3) * 2));
        drawPaddedDecimal(z & 0xFF, 2, 0x5157, ((((D_02023132 & 0x1F00) << 3) + vramBase) + temp6) + (f * 2));
      }
    }
    sub_0800BDBC(((u8 *)spC) + 1, ((u8 *)arg2) + (sp10 * 0x300), (vramBase + ((D_02023132 & 0xC) << 12)) + (((u32)t) << 5));
  }
}
