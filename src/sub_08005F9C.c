extern u32 D_08106E38[];
void setSoundMode(s32);

void sub_08005F9C(u16 a0, u8 a1)
{
    u8 *p = (u8 *)D_08106E38[(u32)a0 * 2];
    u8 v = p[3];

    if (v != 0) {
        setSoundMode(v + (s8)a1);
    }
}
