extern s32 sub_080C31E0(s32, s32);
extern void invokeScriptStep(void *, void *, u32);
extern u32 D_08671BFC;
extern u32 gMainWorkspace;
extern u8 D_0866D704[];

/* Updates the entity's scripted motion, applies range-based sprite flags, and dispatches the next script handler. */ void advanceScriptedEntityMotionB(void *self) {
    u8 *entity = (u8 *)self;
    u8 *sprite = *(u8 **)(entity + 0x38);
    u8 *state = *(u8 **)(entity + 0x3C);
    u8 *motion = state + 0x48;
    s32 motionY;
    s32 __repair_val_1;
    s32 minY;
    s32 trigResult;
    u8 *refData;
    s32 delta;
    s32 rangeCheck;
    u32 scriptIndex;
    u32 gfxFlagsOffset;

    *(u32 *)(state + 0x14) = 0;
    *(u32 *)(state + 0x10) = 0;

    motionY = *(s32 *)(state + 0x0C) - *(s32 *)(*(u8 **)(motion + 0x10) + 8);
    *(s32 *)(state + 0x0C) = motionY;

    minY = *(s32 *)(motion + 4) - 0x800000;
    if (motionY < minY) {
        *(s32 *)(state + 0x0C) = *(s32 *)(motion + 4);
    }

    {
        u32 *a1p = &D_08671BFC;
        s32 a0 = *(s32 *)(motion + 0xC);
        trigResult = sub_080C31E0(a0, *(s32 *)a1p);
    }
    refData = *(u8 **)(motion + 0x10);
    *(s32 *)(state + 8) = *(s32 *)(state + 0x48) + *(s16 *)(refData + 6) * trigResult;

    delta = *(s32 *)(refData + 8);
    if (delta < 0) delta += 0x3F;
    delta >>= 6;

    __repair_val_1 = (*(s32 *)(motion + 0xC) + delta) & 0xFFFF;
    *(s32 *)(motion + 0xC) = __repair_val_1;

    gfxFlagsOffset = 0x18C2;
    rangeCheck = __repair_val_1 + 0xFFFFC000;
    if ((u32)rangeCheck <= 0x7FFF) {
        *(u16 *)sprite |= *(u16 *)((u8 *)&gMainWorkspace + gfxFlagsOffset);
        *(u32 *)(sprite + 0x1C) = 0x80000009;
    } else {
        *(u16 *)sprite |= *(u16 *)((u8 *)&gMainWorkspace + gfxFlagsOffset);
        *(u32 *)(sprite + 0x1C) = 0x8000000B;
    }

    *(u32 *)(entity + 0x14) = (u32)D_0866D704;
    *(s16 *)(entity + 0x22) = *(s16 *)(entity + 0x22) + 1;
    *(u8 *)(entity + *(s16 *)(entity + 0x22) * 2 + 0x19) += 1;
    {
        s16 tmp22 = *(s16 *)(entity + 0x22);
        s32 scaled = tmp22 * 2;
        u8 *p = entity + 0x18;
        p += scaled;
        scriptIndex = *p;
    }
    sub_080C31E0((s32)entity, *(u32 *)(*(u32 *)(entity + 0x14) + scriptIndex * 4));
    *(s16 *)(entity + 0x22) = *(s16 *)(entity + 0x22) - 1;
}
