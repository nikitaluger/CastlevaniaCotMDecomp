extern void sub_080C18AC(void *src, void *dst);
extern u64 sub_080C395C(u64 val, u32 sh);

s32 sub_080C23F8(s32 lo, s32 hi)
{
    u32 work[7];
    s32 flag1, flag2, flag3;
    s32 exp, sh;
    s32 result;

    work[5] = (u32)lo;
    work[6] = (u32)hi;
    sub_080C18AC(&work[5], work);

    flag1 = 0;
    if (work[0] == 2) flag1 = 1;
    if (flag1) return 0;

    flag2 = 0;
    if ((u32)work[0] <= 1) flag2 = 1;
    if (flag2) return 0;

    flag3 = 0;
    if (work[0] == 4) flag3 = 1;
    if (flag3) return work[1] ? 0x80000000 : 0x7FFFFFFF;

    exp = (s32)work[2];
    if (exp < 0) return 0;
    if (exp > 30) return work[1] ? 0x80000000 : 0x7FFFFFFF;

    sh = 60 - exp;
    result = (s32)sub_080C395C(*(u64 *)&work[3], sh);
    if (work[1]) result = -result;
    return result;
}
