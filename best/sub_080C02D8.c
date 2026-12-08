extern u8 sub_080C02CC(void);
extern void sub_080C02B0(void);
void sub_080C02D8(u8 *unused, u8 *state)
{
    u8 v;
    v = sub_080C02CC();
    state[0x19] = v;
    if (v == 0)
        sub_080C02B0();
}
