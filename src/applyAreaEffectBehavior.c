extern u8 gMainWorkspace[];

void sub_0806D588(void *, void *);
void _call_via_r1(void *, void *);

/* Reads the current area's special-behavior flags and applies the matching
 * position adjustment or callback, returning an action code. */
s32 applyAreaEffectBehavior(void *actor, void *sprite, void *position)
{
    u8 *workspace = gMainWorkspace;
    u32 areaFlags = *(u32 *)(workspace + 0x14B8);

    if ((areaFlags & 0xF0) == 0)
        return 0;

    if (areaFlags & 0x80)
        return 1;

    if (areaFlags & 0x10)
    {
        s32 *pos = (s32 *)position;
        s32 delta;
        s32 base;

        delta = *(u8 *)(workspace + 0x14C6);
        delta = delta << 24;
        base = pos[0];
        pos[0] = delta + base - ((s32)*(u8 *)(workspace + 0x14C4) << 24) + *(s32 *)(workspace + 0x14D0);

        delta = *(u8 *)(workspace + 0x14C7);
        delta = delta << 24;
        base = pos[1];
        pos[1] = delta + base - ((s32)*(u8 *)(workspace + 0x14C5) << 24) + *(s32 *)(workspace + 0x14D4);

        sub_0806D588(sprite, position);
        *(u16 *)sprite = *(u16 *)(workspace + 0x18C2);
        return 2;
    }

    if (areaFlags & 0x20)
    {
        s32 *pos = (s32 *)position;
        pos[0] += *(s32 *)(workspace + 0x14D0);
        pos[1] += *(s32 *)(workspace + 0x14D4);
        sub_0806D588(sprite, position);
        *(u16 *)sprite = *(u16 *)(workspace + 0x18C2);
        return 3;
    }

    if (areaFlags & 0x40)
    {
        _call_via_r1(actor, *(void **)((u8 *)actor + 0x24));
        return -4;
    }

    return 0;
}
