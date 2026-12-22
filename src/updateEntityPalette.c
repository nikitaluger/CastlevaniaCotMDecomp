extern void uploadPaletteBlock(s32, s32, s32, s32);
extern void uploadObjPaletteBlock(s32, s32, s32, s32);
extern void invokeScriptStep(void *, void *, s32);

/* Set entity palette from custom palette or default tables, advancing its animation slot. */ void updateEntityPalette(u8 *entity) {
    s32 paletteSrc = 0;
    s8 customPalette = *(s8 *)((s8 *)entity + 0x4C);

    if (customPalette != 0) {
        switch (*(u8 *)(entity + *(s16 *)(entity + 0x22) * 2 + 0x19) & 7) {
        case 0: paletteSrc = 0x0841FBC4; break;
        case 2: paletteSrc = 0x0841FBE4; break;
        case 4: paletteSrc = 0x0841FC04; break;
        case 6: paletteSrc = 0x0841FC24; break;
        }
        if (!(*(u8 *)(entity + *(s16 *)(entity + 0x22) * 2 + 0x19) & 1)) {
            uploadPaletteBlock(1, paletteSrc, 0, 1);
            uploadObjPaletteBlock(1, paletteSrc, 0, 1);
        }
    } else {
        uploadPaletteBlock(1, 0x0841FBA4, 0, 1);
        uploadObjPaletteBlock(1, 0x0841FB84, 0, 1);
        *(s8 *)(entity + *(s16 *)(entity + 0x22) * 2 + 0x19) = 0;
        {
            const u32 *animTable = (const u32 *)0x08671BC0;
            void *animSlot = entity + 0x18;
            invokeScriptStep(animSlot, entity + 0x22, *animTable);
        }
    }
}
