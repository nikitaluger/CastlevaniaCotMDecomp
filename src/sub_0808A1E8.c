void sub_0808A1E8(void *arg0) {
    u32 k2 = 0;
    s32 temp_r4;
    s32 temp_r6;
    void *temp_r7;
    s32 *base;

    temp_r4 = *(s32 *)((u8 *)arg0 + 0x6C);
    temp_r7 = (u8 *)temp_r4 + 4;
    temp_r6 = *(s32 *)((u8 *)arg0 + 0x38);
    base = (s32 *)0x02025FF0;
    if (base[5] == 6) {
        s32 temp_r4_2 = temp_r4 + 0x20;
        sub_08003A6C(temp_r4_2, k2, 0x0850643C);
        sub_08003740(temp_r4_2, temp_r6);
        *(s32 *)((u8 *)temp_r7 + 0x2C) = 0x40;
        base[7] = 0x10;
        *(s8 *)((*(s16 *)((u8 *)arg0 + 0x22) * 2) + (u8 *)arg0 + 0x19) = 0;
        {
            s32 *advanceTable = (s32 *)0x08671BB0;
            sub_080C31E4((u8 *)arg0 + 0x18, (u8 *)arg0 + 0x22, *advanceTable);
        }
    }
    sub_0806D588(temp_r6, temp_r7);
}
