extern u16 gKind87EffectLayerAttrs[];
extern u16 gKind87EffectLayerAttrsB[];
extern u16 gKind87EffectLayerAttrsC[];

struct S_1C9F8 {
    u8 pad[0x28];
    u8 * volatile field28;
};

/**
 * Applies a Kind87 effect layer's attributes: selects a four-word attribute record from
 * gKind87EffectLayerAttrs (or one of two alternates) from the part's kind value, copies it into the
 * layer, and for two kinds also clears a layer flag.
 */
void setKind87EffectLayerAttrs(u8 *object, u8 *part)
{
    u16 *attrs;
    struct S_1C9F8 *state;
    s32 kind;

    state = *(struct S_1C9F8 **)(object + 0x3C);
    attrs = gKind87EffectLayerAttrs;
    kind = *(u16 *)(part + 0x28) - 0x32;

    switch (kind) {
    case 0:
    case 1:
        state->field28[1] = 0;
        break;
    case 9:
        attrs = gKind87EffectLayerAttrsB;
        break;
    case 2:
    case 4:
        attrs = gKind87EffectLayerAttrsC;
        break;
    }

    *(u16 *)(state->field28 + 6) = attrs[0];
    *(u16 *)(state->field28 + 8) = attrs[1];
    *(u16 *)(state->field28 + 0xA) = attrs[2];
    *(u16 *)(state->field28 + 0xC) = attrs[3];
}
