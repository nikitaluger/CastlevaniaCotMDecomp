extern u8 gGameStatus[];
extern u8 gMainWorkspace[];
void recordSpawnEvent(void)
{
  u8 *r5;
  u8 r2;
  u32 r4_2;
  u8 *p0;
  u8 r3;
  u32 tmp;
  u8 *p1;
  u8 r4v;
  u32 r1v_1;
  u32 r1v_2;
  u32 *new_var;
  u32 r0;
  u32 r2v;
  u8 *p2;
  {
  r5 = gGameStatus;
  r2 = gMainWorkspace[0x14ED];
  p0 = r5 + 0x305U;
  r3 = *p0;
  r1v_1 = r3 << 4;
  tmp = r1v_1;
  r4_2 = 0x305U - 1;
  p1 = r5 + r4_2;
  r4v = *p1;
  tmp = tmp + r4v;
  }
  if (r2 != tmp)
  {
    return;
  }
  r1v_2 = r3 - 1;
  r0 = (r1v_2 << 2) + r1v_2;
  r0 = r0 << 1;
  new_var = &r0;
  r0 = (*new_var) - 1;
  r0 = r4v + (*new_var);
  r2v = 0xC8 << 2;
  p2 = r5 + r2v;
  r0 = r0 + ((u32) p2);
  *((u8 *) (*new_var)) = 1;
}

