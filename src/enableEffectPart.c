struct EffectPart {
    u8 pad[0x4C];
    u8 mode;
};

/* Turn a linked effect/part object on (mode flag at +0x4C = 1). */
void enableEffectPart(struct EffectPart *part) {
    part->mode = 1;
}
