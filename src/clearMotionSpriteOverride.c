void clearMotionSpriteOverride(u16 *arg0, void *arg1)
{
    if (*arg0 & 0xC) {
        ((u8 *)arg1)[1] = 0;
    }
}
