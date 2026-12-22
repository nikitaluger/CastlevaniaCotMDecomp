void sub_080160A0(s32, s32, s32, s32, void *);

/* Spawn or update a sub-effect for the entity: computes its velocity from the
 * entity position and the animator's part at animator+0x48, and for an effect
 * flagged as fixed-point (0x1000) copies its flags and its offset relative to
 * that part instead. */
/**
 * Positions a spawned sub-effect for its owner: when the effect is flagged fixed-point (0x1000), it
 * copies the effect flags and the offset of the effect relative to the animator part at work+0x48,
 * otherwise it re-seeds the effect from the owner's position and that part.
 */
void updateSpawnedEffect(void *owner, void *effect)
{
    u8 *ownerWork = *(u8 **)((u8 *)owner + 0x3C);
    u8 *animatorPart = ownerWork + 0x48;

    if (*(u16 *)((u8 *)effect) & 0x1000)
    {
        if (*(u16 *)((u8 *)effect + 2) & 1)
            *(u16 *)((u8 *)effect + 2) |= 0x400;

        if (*(s16 *)(animatorPart + 0x10) == 0)
        {
            *(s16 *)(animatorPart + 0x10) = 1;
            sub_080160A0(*(s32 *)(ownerWork + 8), *(s32 *)(ownerWork + 0xC),
                         *(s32 *)(animatorPart + 8), *(s32 *)(animatorPart + 0xC), effect);
        }
        else
        {
            u8 *effectTarget = *(u8 **)((u8 *)effect + 0x1C);
            u16 flags = *(u16 *)((u8 *)effect + 2);
            s32 zero = 0;
            u8 *effectTargetReload;
            *(u16 *)effectTarget = flags;
            effectTargetReload = *(u8 *volatile *)((u8 *)effect + 0x1C);
            *(s32 *)(effectTargetReload + 4) = zero;
            *(s32 *)(effectTargetReload + 8) = zero;
            *(s32 *)(effectTargetReload + 0xC) = *(s32 *)(ownerWork + 8) - *(s32 *)(animatorPart + 8);
            *(s32 *)(effectTargetReload + 0x10) = *(s32 *)(ownerWork + 0xC) - *(s32 *)(animatorPart + 0xC);
        }
    }
    else
    {
        sub_080160A0(*(s32 *)(ownerWork + 8), *(s32 *)(ownerWork + 0xC),
                     *(s32 *)(animatorPart + 8), *(s32 *)(animatorPart + 0xC), effect);
    }
}
