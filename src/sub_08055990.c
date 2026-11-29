extern u16 D_080CFB70[];

void sub_08055990(void *arg0, void *arg1)
{
  u8 *table = (u8 *)D_080CFB70;

  switch (*(u16 *)((u8 *)arg0 + 0x28)) {
    case 0:
      table += 8;
      break;
    case 3:
      table += 16;
      break;
  }

  *(u16 *)((u8 *)*(vu32 *)((u8 *)arg1 + 0x28) + 6) = *(u16 *)(table + 0);
  *(u16 *)((u8 *)*(vu32 *)((u8 *)arg1 + 0x28) + 8) = *(u16 *)(table + 2);
  *(u16 *)((u8 *)*(vu32 *)((u8 *)arg1 + 0x28) + 10) = *(u16 *)(table + 4);
  *(u16 *)((u8 *)*(vu32 *)((u8 *)arg1 + 0x28) + 12) = *(u16 *)(table + 6);
}
