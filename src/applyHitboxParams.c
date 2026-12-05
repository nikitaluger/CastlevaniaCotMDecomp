extern u16 D_080CE738[];
extern u16 D_080CE740[];

struct Hitbox1EF8C {
    u8 pad[1];
    u8 flag;
    u8 pad2[4];
    u16 maxX;
    u16 maxY;
    u16 minX;
    u16 minY;
};

/* Set a hitbox object's max/min bounds from a small params table, keyed by an entity id; for certain ids also clear two flag bits. */ void applyHitboxParams(u8 *entity, u8 *target) {
    u16 *params = D_080CE738;
    s32 idx = *(u16 *)(entity + 0x28) - 0x29;

    switch (idx) {
    case 0:
    case 2:
    case 7:
    case 11:
    case 15:
        ((struct Hitbox1EF8C *)*(struct Hitbox1EF8C **)(target + 0x28))->flag &= 0xFA;
        break;
    case 19:
        params = D_080CE740;
        break;
    default:
        break;
    }

    ((struct Hitbox1EF8C *)*(struct Hitbox1EF8C **)(target + 0x28))->maxX = params[0];
    ((struct Hitbox1EF8C *)*(struct Hitbox1EF8C **)(target + 0x28))->maxY = params[1];
    ((struct Hitbox1EF8C *)*(struct Hitbox1EF8C **)(target + 0x28))->minX = params[2];
    ((struct Hitbox1EF8C *)*(struct Hitbox1EF8C **)(target + 0x28))->minY = params[3];
}
