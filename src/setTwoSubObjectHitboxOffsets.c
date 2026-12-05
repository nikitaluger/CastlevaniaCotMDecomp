extern u16 gTwoHitboxOffsetTable[];
extern u16 gTwoHitboxOffsetTableAltA[];
extern u16 gTwoHitboxOffsetTableAltB[];

struct TwoSubObjectOffsets {
    u8 pad[1];
    u8 kind;
    u8 pad2[4];
    s16 x0, y0, x1, y1;
};

void setTwoSubObjectHitboxOffsets(u8 *actor, u8 *sprite) {
    // Copy the two (x, y) hitbox offsets for the current animation into the
    // three render parts of the two-sub-object weapon.
    u8 *work = *(u8 **)(actor + 0x3c);
    u8 *workExt = work + 0x48;
    u16 *offs0 = gTwoHitboxOffsetTable;
    u16 *offs1 = offs0 + 4;
    u16 *offs2 = offs0 + 8;
    u32 animIndex = *(u16 *)(sprite + 0x28);

    switch (animIndex) {
    case 0:
    case 5:
        offs0 = gTwoHitboxOffsetTable;
        offs1 = offs0 + 4;
        offs2 = offs0 + 8;
        break;
    case 10:
    case 16:
        offs1 = gTwoHitboxOffsetTableAltA;
        break;
    case 21:
        offs0 = gTwoHitboxOffsetTableAltB;
        offs1 = offs0 + 4;
        offs2 = offs0 + 8;
        break;
    default:
        break;
    }

    ((struct TwoSubObjectOffsets *)*(u8 **)(work + 0x28))->x0 = offs0[0];
    ((struct TwoSubObjectOffsets *)*(u8 **)(work + 0x28))->y0 = offs0[1];
    ((struct TwoSubObjectOffsets *)*(u8 **)(work + 0x28))->x1 = offs0[2];
    ((struct TwoSubObjectOffsets *)*(u8 **)(work + 0x28))->y1 = offs0[3];
    ((struct TwoSubObjectOffsets *)*(u8 **)(workExt + 0xC))->x0 = offs1[0];
    ((struct TwoSubObjectOffsets *)*(u8 **)(workExt + 0xC))->y0 = offs1[1];
    ((struct TwoSubObjectOffsets *)*(u8 **)(workExt + 0xC))->x1 = offs1[2];
    ((struct TwoSubObjectOffsets *)*(u8 **)(workExt + 0xC))->y1 = offs1[3];
    ((struct TwoSubObjectOffsets *)*(u8 **)(workExt + 8))->x0 = offs2[0];
    ((struct TwoSubObjectOffsets *)*(u8 **)(workExt + 8))->y0 = offs2[1];
    ((struct TwoSubObjectOffsets *)*(u8 **)(workExt + 8))->x1 = offs2[2];
    ((struct TwoSubObjectOffsets *)*(u8 **)(workExt + 8))->y1 = offs2[3];
}
