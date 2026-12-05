s32 getAttackEffectIndex(void)
{
    s32 v;

    v = *(s16 *)0x020279E8;
    switch (v) {
    case 1:
        return 0;
    case 3:
        return 1;
    }
    return -1;
}
