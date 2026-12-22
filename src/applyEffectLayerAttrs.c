extern u16 gKind55EffectLayerAttrs[];
extern u16 gKind55EffectLayerAttrsB[];
extern u16 gKind55EffectLayerAttrsC[];

struct Node { u8 pad[0x28]; u8 * volatile field28; };

/**
 * Applies an effect layer's attributes: selects a four-word attribute record from
 * gKind55EffectLayerAttrs (or one of two alternates) from the part's kind value, copies it into the
 * layer, and for two kinds also clears a layer flag.
 */
void applyEffectLayerAttrs(void *object, void *part) {
    struct Node *state = *(struct Node **)((u8 *)object + 0x3C);
    u16 *attrs = gKind55EffectLayerAttrs;
    u16 kind = *(u16 *)((u8 *)part + 0x28);
    switch (kind - 0x32) {
    case 0:
    case 1:
        *(u8 *)(state->field28 + 1) = 0;
        break;
    case 9:
        attrs = gKind55EffectLayerAttrsB;
        break;
    case 2:
    case 4:
        attrs = gKind55EffectLayerAttrsC;
        break;
    }
    *(u16 *)(state->field28 + 6) = attrs[0];
    *(u16 *)(state->field28 + 8) = attrs[1];
    *(u16 *)(state->field28 + 0xA) = attrs[2];
    *(u16 *)(state->field28 + 0xC) = attrs[3];
}
