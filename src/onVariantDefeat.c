extern void setGameStatusBit(u16);
extern void playSound(u16);
extern void sub_080C31E0(void *, s32);
extern void startScriptStep(void *, void *, s32);
extern u8 gGameStatus[];
extern u8 gVariantOutcomeTable[];
extern u8 gScriptCmdCallbackTable[];

struct VS { u16 flags; u16 pad; u8 *sub; };

void onVariantDefeat(u8 *entity) {
    u8 *status = gGameStatus;
    struct VS *variantSrc = *(struct VS **)(entity + 0xAC);
    u16 variant;
    u16 effect;
    s16 slot;
    u8 command;
    u8 *r4b;
    u32 **cbSlot;

    variantSrc->flags |= 4;
    do { { setGameStatusBit(*(u16 *)(variantSrc->sub + 8)); } } while (0);
    variant = *(u16 *)(variantSrc->sub + 6) & 0xF;
    switch (variant) {
    case 0: status[0x3C7] = 1; break;
    case 1: status[0x3C8] = 1; break;
    case 2: status[0x3C9] = 1; break;
    case 3: status[0x3CA] = 1; break;
    case 4: status[0x3CB] = 1; break;
    case 5: break;
    case 6: status[0x3CC] = 1; break;
    case 7: status[0x3CD] = 1; break;
    case 8: status[0x3CE] = 1; break;
    default: break;
    }
    { playSound(0x1B4); }
    {
        u8 *table = gVariantOutcomeTable;
        effect = *(u16 *)(table + ((*(u16 *)(variantSrc->sub + 6) & 0xF) << 3));
    }
    if (effect == 0xFFFF) {
        sub_080C31E0(entity, *(s32 *)(entity + 0x24));
    } else {
        slot = *(s16 *)(entity + 0x22);
        *(u8 *)(entity + slot * 2 + 0x19) = 0;
        cbSlot = (u32 **)&gScriptCmdCallbackTable;
        r4b = (u8 *)((char *)entity + 0x18);
        startScriptStep(r4b, (char *)entity + 0x22, (s32)*cbSlot);
        slot = *(s16 *)(entity + 0x22);
        *(u8 *)(entity + slot * 2 + 0x19) += 1;
        slot = *(s16 *)(entity + 0x22);
        r4b += slot * 2;
        command = *r4b;
        ((void (**)(void *))*(u32 *)(entity + 0x14))[command](entity);
    }
}
