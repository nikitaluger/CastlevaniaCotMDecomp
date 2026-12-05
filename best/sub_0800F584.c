void loadTileGfx(u16 a, s32 b, s32 c);
void drawDecimalNumber(u32 a, s32 b, s32 c, void *d);
u8 sub_08086E78(u8 a, u8 b);
u32 divideInt(u32 a, u32 b);
void decompressToVram(u32 a, void *b);
void postDisplaySprite(s32 a, void *b, void *c, s32 d, s32 e);
struct S25368
{
  u8 _0[0x30C];
  u8 a[0xA];
  u8 b[0xA];
};
extern struct S25368 gGameStatus;
extern u8 gRoomCounterAdjustTable[];
extern u16 D_080CB082[10][10];
extern u8 D_080CB14A[10][10];
extern u32 D_0866CFDC[];
void sub_0800F584(u8 arg0, u8 arg1)
{
  u8 *new_var;
  u32 result;
  u8 temp;
  result = 0;
  do { temp = gGameStatus.a[arg1 - 1]; } while (0);
  if ((temp == 0) || (gGameStatus.b[arg0 - 1] == 0))
  {
    loadTileGfx(0x816A, 2, 0xFC0);
    drawDecimalNumber(0, 3, 0x511C, (void *) 0x0600EB48);
  }
  else
    if (sub_08086E78(arg0, arg1) != 0)
  {
    u32 off = result = ((arg1 - 1) * 12) + ((arg0 - 1) * 120);
    if ((*((u32 *) (gRoomCounterAdjustTable + off))) != 0)
    {
      result = divideInt(*((u32 *) (gRoomCounterAdjustTable + off)), 0x444);
    }
    else
    {
      new_var = (gRoomCounterAdjustTable + off) + 6;
      result = *((u16 *) new_var);
    }
    loadTileGfx(D_080CB082[arg0 - 1][arg1 - 1], 2, 0xFC0);
    drawDecimalNumber(result, 3, 0x511C, (void *) 0x0600EB48);
    result = D_080CB14A[arg0 - 1][arg1 - 1];
  }
  else
  {
    loadTileGfx(0x8169, 2, 0xFC0);
    drawDecimalNumber(0, 3, 0x511C, 0x0600EB48);
  }
 do { decompressToVram(D_0866CFDC[result], (void *) 0x0600B7E0); } while (0);
  postDisplaySprite(1, (void *) 0x0600B7E0, (void *) 0x0600B740, 0xA0, 0x10);
}
