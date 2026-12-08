extern void playSound(s32 id);
extern void spawnVariant2Effect(s32 x, s32 y, s32 type);

void sub_080BCB9C(u8 *arg0)
{
    u8 *sprite = *(u8 **)(arg0 + 0x38);
    u8 *work = *(u8 **)(arg0 + 0x3c);
    s32 x;

    playSound(0x189);

    x = *(s32 *)(work + 8) + ((*(u16 *)(sprite + 2) & 0x10) ? -0x40000 : 0x40000);

    spawnVariant2Effect(x, *(s32 *)(work + 12) + 0xE0000, 8);

    ((void (*)(void *))*(u32 *)(arg0 + 0x24))(arg0);
}
