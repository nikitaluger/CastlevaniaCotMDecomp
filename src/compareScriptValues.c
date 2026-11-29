/* Three-way comparison of two tagged values (kind 0/1 null/bool, 2 reference,
 * 4 number): orders by kind first, then by the stored number and data fields. */
s32 compareScriptValues(void *a, void *b)
{
    s32 aNullLike;
    s32 bNullLike;
    s32 aIsNum;
    s32 bIsNum;
    s32 aIsNum2;
    s32 bIsNum2;
    s32 aIsRef;
    s32 bIsRef;
    s32 bIsRef2;
    u32 aKind;
    u32 bKind;
    u32 aKind2;
    s32 aNum;
    s32 bNum;
    s32 aField8;
    s32 bField8;
    s32 result;
    u32 aFieldC1;
    u32 aFieldC2;
    u32 bFieldC1;
    u32 bFieldC2;
    u32 aIsRef3;
    u32 aField10;
    u32 bField10;

    aNullLike = 0;
    aKind = *((u32 *) a);
    if (aKind <= 1U)
    {
        aNullLike = 1;
    }
    if (aNullLike != 0)
    {
        return 1;
    }
    bNullLike = 0;
    bKind = *((u32 *) b);
    if (bKind <= 1U)
    {
        bNullLike = 1;
    }
    if (bNullLike != 0)
    {
        return 1;
    }
    aIsNum = 0;
    if (aKind == 4)
    {
        aIsNum = 1;
    }
    if (aIsNum != 0)
    {
        bIsNum = 0;
        if (bKind == 4)
        {
            bIsNum = 1;
        }
        if (bIsNum != 0)
        {
            return (*((s32 *) (((u8 *) b) + 4))) - (*((s32 *) (((u8 *) a) + 4)));
        }
    }
    aIsNum2 = 0;
    aKind2 = *((u32 *) a);
    if (aKind2 == 4)
    {
        aIsNum2 = 1;
    }
    if (aIsNum2 != 0)
    {
        goto tailA;
    }
    bIsNum2 = 0;
    if (bKind == 4)
    {
        bIsNum2 = 1;
    }
    if (bIsNum2 != 0)
    {
    tailB:
        result = ((*((s32 *) (((u8 *) b) + 4))) != 0) ? (1) : (-1);

        goto ret;
    }
    aIsRef = 0;
    if (aKind2 == 2)
    {
        aIsRef = 1;
    }
    if (aIsRef != 0)
    {
        bIsRef = 0;
        if (bKind == 2)
        {
            bIsRef = 1;
        }
        if (bIsRef != 0)
        {
            return 0;
        }
    }
    aIsRef3 = 0;
    if (aKind2 == 2)
    {
        aIsRef3 = 1;
    }
    if (aIsRef3 != 0)
    {
        goto tailB;
    }
    bIsRef2 = 0;
    if (bKind == 2)
    {
        bIsRef2 = 1;
    }
    if (bIsRef2 != 0)
    {
    tailA:
        result = ((*((s32 *) (((u8 *) a) + 4))) != 0) ? (-1) : (1);

        goto ret;
    }
    goto f4sec;
    ret:
    return result;

    f4sec:
    bNum = *((s32 *) (((u8 *) b) + 4));

    aNum = *((s32 *) (((u8 *) a) + 4));
    if (aNum != bNum)
    {
        return (aNum != 0) ? (-1) : (1);
    }
    aField8 = *((s32 *) (((u8 *) a) + 8));
    bField8 = *((s32 *) (((u8 *) b) + 8));
    if (aField8 > bField8)
    {
        return (aNum != 0) ? (-1) : (1);
    }
    if (aField8 < bField8)
    {
        return (aNum != 0) ? (1) : (-1);
    }
    aField10 = *((u32 *) (((u8 *) a) + 0x10));
    bField10 = *((u32 *) (((u8 *) b) + 0x10));
    if (aField10 > bField10)
    {
        return (aNum != 0) ? (-1) : (1);
    }
    if (aField10 == bField10)
    {
        aFieldC1 = *((u32 *) (((u8 *) a) + 0xC));
        bFieldC1 = *((u32 *) (((u8 *) b) + 0xC));
        if (aFieldC1 > bFieldC1)
        {
            return (aNum != 0) ? (-1) : (1);
        }
    }
    if (bField10 > aField10)
    {
        return (aNum != 0) ? (1) : (-1);
    }
    if (bField10 == aField10)
    {
        bFieldC2 = *((u32 *) (((u8 *) b) + 0xC));
        aFieldC2 = *((u32 *) (((u8 *) a) + 0xC));
        if (bFieldC2 > aFieldC2)
        {
            return (aNum != 0) ? (1) : (-1);
        }
    }
    return 0;
}
