extern u8 gGameStatus[];
void sub_0806D844(s32 amount)
{
    u8 *state = gGameStatus;
    s32 *value = (s32 *)(state + 0x2CC);
    s32 newValue = *value - amount;
    *value = newValue;
    if (newValue < 0)
    {
        *value = 0;
    }
}
