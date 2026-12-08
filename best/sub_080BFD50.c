extern u8 ld_r3_tp_adr_i(void);
void sub_080BFD50(u8 *unused, u8 *state)
{
    u8 v;
    v = ld_r3_tp_adr_i();
    state[0x0C] = v - 0x40;
    state[0x00] = state[0x00] | 0x0C;
}
