extern u8 D_020227EC[];
inline u8 *inline_fn(u8 *arg0, u32 arg1)
{
  return arg0 + arg1;
}

void sub_080065D4(s32 start, s32 end, u32 col, u16 value)
{
  s32 i;
  u32 temp;
  u32 colOff;
  unsigned char pad;
  int k2;
  u8 (*new_var)[];
  i = start;
  if (start > end)
  {
    return;
  }
 do { do { temp = col << 5; } while (0); do { if (i <= end) { colOff = temp; do { *((u16 *) inline_fn(inline_fn(inline_fn(D_020227EC, i * 72), 0x00), colOff)) = value; *((u16 *) inline_fn(inline_fn(inline_fn(D_020227EC, i * 72), 0x02), colOff)) = value; *((u16 *) inline_fn(inline_fn(inline_fn(D_020227EC, i * 72), 0x04), colOff)) = value; *((u16 *) inline_fn(inline_fn(inline_fn(D_020227EC, i * 72), 0x06), colOff)) = value; *((u16 *) inline_fn(inline_fn(inline_fn(D_020227EC, i * 72), 0x08), colOff)) = value; *((u16 *) inline_fn(inline_fn(inline_fn(D_020227EC, i * 72), 0x0a), colOff)) = value; *((u16 *) inline_fn(inline_fn(inline_fn(D_020227EC, i * 72), 0x0c), colOff)) = value; *((u16 *) inline_fn(inline_fn(inline_fn(D_020227EC, i * 72), 0x0e), colOff)) = value; new_var = &D_020227EC; *((u16 *) inline_fn(inline_fn(inline_fn(*new_var, i * 72), 0x10), colOff)) = value; *((u16 *) inline_fn(inline_fn(inline_fn(D_020227EC, i * 72), 0x12), colOff)) = value; *((u16 *) inline_fn(inline_fn(inline_fn(D_020227EC, i * 72), 0x14), colOff)) = value; *((u16 *) inline_fn(inline_fn(inline_fn(D_020227EC, i * 72), 0x16), colOff)) = value; *((u16 *) inline_fn(inline_fn(inline_fn(D_020227EC, i * 72), 0x18), colOff)) = value; *((u16 *) inline_fn(inline_fn(inline_fn(D_020227EC, i * 72), 0x1a), colOff)) = value; *((u16 *) inline_fn(inline_fn(inline_fn(D_020227EC, i * 72), k2), colOff)) = value; *((u16 *) inline_fn(inline_fn(inline_fn(D_020227EC, i * 72), 0x1e), colOff)) = value; k2 = 0x1c; i++; } while (i <= end); } } while (0); } while (0);
}
