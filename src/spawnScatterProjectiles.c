extern s32 randomSignedOffset(s32 range);
extern u32 scaleByRandom(u32 factor);
extern void *spawnSeededEffect(s32 xFixed, s32 yFixed, s32 value5C, s32 value6C, s32 value7C, s32 value8C);
extern void sub_080C31E0(void *entity, s32 cb);

/* Spawns scatter projectiles with randomized positions/velocities, decrementing a counter, and advances the script when finished. */ void spawnScatterProjectiles(void *arg0)
{
    u8 *work = *(u8 **)((u8 *)arg0 + 0x3C);
    u16 *parts = (u16 *)(work + 0x48);
    s32 x;
    s32 y;
    s32 r7;
    s32 r3;
    u32 tmp;

    parts[3]--;
    x = *(s32 *)(work + 8) + randomSignedOffset(0x40000);
    if ((s16)parts[3] == 5)
    {
        y = *(s32 *)(work + 0xC) + (s32)0xFFE40000;
    }
    else
    {
        y = (*(s32 *)(work + 0xC) - (s32)scaleByRandom(0x100000)) + (s32)0xFFFC0000;
    }
    scaleByRandom(0x10000);
    if ((s16)parts[3] == 5)
    {
        r7 = 0x2000;
        r3 = (s32)0xFFFFC000;
    }
    else
    {
        r7 = (s32)scaleByRandom(0x10000);
        r3 = (s32)0xFFFF8000 - (s32)scaleByRandom(0x10000);
    }
    if ((s16)parts[7] > 0)
    {
        r7 = -r7;
    }
    spawnSeededEffect(x, y, r7, r3, (s16)parts[3], *(s16 *)(work + 0x1C));
    if ((s16)parts[3] <= 0)
    {
        sub_080C31E0(arg0, *(s32 *)((u8 *)arg0 + 0x24));
    }
}
