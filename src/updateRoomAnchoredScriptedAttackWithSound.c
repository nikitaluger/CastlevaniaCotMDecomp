extern s32 isOutsideCameraBounds(s32, s32);
extern void sub_080C31E0(void *, s32);
extern void sub_080119B4(void *, s32, s32, s32, s32);
extern void playSound(u16);
extern void sub_080C050C(u16);
extern u8 D_0866F8FC[];
extern u8 gCameraState[];
extern u8 gMainWorkspace[];

void updateRoomAnchoredScriptedAttackWithSound(u8 *entity) {
    u8 *gfx = *(u8 **)(entity + 0x38);
    u8 *body = *(u8 **)(entity + 0x3C);
    u8 *bodyData = body + 0x34;
    s32 r;
    s32 sel;
    u32 layerOffset;
    u32 centerX;
    u32 centerY;
    u8 *layerTable;
    u8 *activeLayer;
    u8 *xTable;
    u8 *yTable;
    u32 activeLayerOffset;
    u32 orMask = 0x40;

    r = isOutsideCameraBounds(*(s32 *)(body + 8), *(s32 *)(body + 0xC));
    if (r == 1) {
        *(u8 *)(*(u8 **)(bodyData + 8) + 1) = 0;
        *(u8 *)(gfx + 0x2A) &= 0xBF;
        if ((*(u16 *)(body + 2) & 0x104) == 0)
            ;
        else
            goto END;
        goto CONT;
    }
    *(u8 *)(*(u8 **)(bodyData + 8) + 1) = 1;
    orMask = 0x40 | *(u8 *)(gfx + 0x2A);
    *(u8 *)(gfx + 0x2A) = orMask;
CONT:
    *(s32 *)(entity + 0x14) = (s32)D_0866F8FC;
    *(u16 *)(entity + 0x22) = *(u16 *)(entity + 0x22) + 1;
    *(u8 *)(entity + *(s16 *)(entity + 0x22) * 2 + 0x19) += 1;
    {
        s32 ctrlOffset = *(s16 *)(entity + 0x22) * 2;
        u8 *ctrlBase = entity + 0x18;
        u8 stateId = *(u8 *)((u32)ctrlBase + (u32)ctrlOffset);
        sub_080C31E0(entity, *(s32 *)(*(s32 *)(entity + 0x14) + stateId * 4));
    }
    *(u16 *)(entity + 0x22) -= 1;
    if ((*(u16 *)(entity + 2) & 0x8000) != 0)
        goto END;
    if (*(s16 *)(bodyData + 0xC) != 0)
        goto L;
    if ((*(u16 *)(body + 2) & 4) != 0)
        goto L;
    sub_080119B4(body, 0x16C1, 0x1F0000, 0x100000, 0xF0000);
L:
    sel = *(s16 *)(bodyData + 0xE);
    if (sel == 2) goto case2;
    if (sel > 2) goto caseGt2;
    if (sel == 1) goto case1;
    goto TAIL;
caseGt2:
    if (sel == 3) goto case3;
    goto TAIL;
case1:
    playSound(0x1B9);
    *(u16 *)(bodyData + 0xE) = 2;
    goto TAIL;
case2:
    if (*(s16 *)(bodyData + 0xC) != 0) goto TAIL;
    sub_080C050C(0x1B9);
    *(u16 *)(bodyData + 0xE) = 0;
    goto TAIL;
case3:
    sub_080C050C(0x1B9);
    *(u16 *)(bodyData + 0xE) = 0;
TAIL:
    *(u16 *)(bodyData + 0xE) = *(u16 *)(bodyData + 0xE);
    *(u16 *)(bodyData + 0xC) = 0;
    *(u16 *)(*(u8 **)(bodyData + 4) + 4) = *(u16 *)(body + 0xA);
    {
        u8 *p6 = *(u8 * volatile *)(bodyData + 4) + 6;
        u32 mask = 0xFFFF0000;
        *(u16 *)p6 = *(u16 *)(body + 0xE) - 0xF;
        layerTable = gCameraState;
        activeLayerOffset = 0x18A8;
        activeLayer = gMainWorkspace + activeLayerOffset;
        layerOffset = ((u32)*activeLayer + 1) * 0x40;
        xTable = layerTable + 0x1278;
        centerX = *(u32 *)(xTable + layerOffset);
        *(u32 *)(gfx + 0x14) = *(u32 *)(body + 8) - ((centerX + 0x8000) & mask);

        layerOffset = ((u32)*activeLayer + 1) * 0x40;
        yTable = layerTable + 0x127C;
        centerY = *(u32 *)(yTable + layerOffset);
        *(u32 *)(gfx + 0x18) = *(u32 *)(body + 0xC) - ((centerY + 0xFFFF8000) & mask);
    }
END:
    return;
}
