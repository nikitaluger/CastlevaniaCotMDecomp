s32 getTrackedSpriteBehaviorIndex(void)
{
    if (*(s16 *)0x020279E8 == 1) {
        return 0;
    }
    return -1;
}
