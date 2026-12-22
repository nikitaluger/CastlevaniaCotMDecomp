extern u16 gObjectKindEffectAffineParams[];

struct Unk507E0 {
    u8 pad[0x28];
    u16 * volatile field;
};

/**
 * Configures an object effect's affine parameters: picks the parameter set for the object's kind
 * (clearing flag bits for some kinds, using an offset set for others) and copies four values into the
 * effect's field.
 */
void applyObjectKindAffineParams(u8 *obj, struct Unk507E0 *effect) {
    register u16 *params = gObjectKindEffectAffineParams;
    u16 kind = *(u16 *)(obj + 0x28);

    switch (kind) {
    case 0x33:
    case 0x39:
    case 0x3B:
    case 0x3D:
        ((u8 *)effect->field)[1] &= 0xFA;
        break;
    case 0x34:
        params = gObjectKindEffectAffineParams + 4;
        break;
    case 0x36:
        params = gObjectKindEffectAffineParams + 8;
        break;
    }

    effect->field[3] = params[0];
    effect->field[4] = params[1];
    effect->field[5] = params[2];
    effect->field[6] = params[3];
}
