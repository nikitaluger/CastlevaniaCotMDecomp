extern u16 D_080CFB1C[];
extern u16 D_080CFB24[];
extern u16 D_080CFB2C[];
extern u16 D_080CFB34[];
extern u16 D_080CFB3C[];

struct DirectionHitboxTarget {
    u8 pad[0x28];
    u16 * volatile hitbox;
};

/**
 * Copy the directional hitbox for the sprite's current direction into the
 * target: the direction at sprite+0x28 (0..8, even) selects one of five
 * four-word boxes, written to words 3-6 of the pointer at work+0x28.
 */
void applyDirectionalHitbox(u8 *sprite, struct DirectionHitboxTarget *work) {
    u16 *offsets = D_080CFB1C;
    u16 direction = *(u16 *)(sprite + 0x28);
    switch (direction) {
        case 0: offsets = D_080CFB1C; break;
        case 2: offsets = D_080CFB24; break;
        case 4: offsets = D_080CFB2C; break;
        case 6: offsets = D_080CFB34; break;
        case 8: offsets = D_080CFB3C; break;
    }
    work->hitbox[3] = offsets[0];
    work->hitbox[4] = offsets[1];
    work->hitbox[5] = offsets[2];
    work->hitbox[6] = offsets[3];
}
