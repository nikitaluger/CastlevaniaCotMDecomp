struct SpriteConfig {
    u8 unk0; u8 kind; u8 subKind; u8 active;
    u16 tableA; u16 offset0; u16 offset1; u16 offset2; u16 offset3; u16 tableB;
    u32 sprite;
};
struct ConfigEntry { u16 value0; u16 pad; u16 value4; };
struct SpriteConfig *allocEffectPart(void);
void sub_080C31E0(void *, void *);

/* Allocates and initializes a sprite config part for an actor, filling it from
 * the sprite kind table and default offsets, or jumps to the actor state
 * handler if allocation fails. */
void allocSpriteConfigPart(void *actor, u8 *actorWork, s32 spriteId) {
    u16 *defaultOffsets = (u16 *)0x080CF1F0;
    struct SpriteConfig *config = allocEffectPart();
    *(struct SpriteConfig **)(actorWork + 0x28) = config;
    if (config == NULL) {
        sub_080C31E0(actor, *(void **)((u8 *)actor + 0x24));
        return;
    }
    config->kind = 5;
    (*(struct SpriteConfig **)(actorWork + 0x28))->subKind = 8;
    (*(struct SpriteConfig **)(actorWork + 0x28))->active = 1;
    {
        struct SpriteConfig *configSlot;
        u8 *kindTable;
        configSlot = *(struct SpriteConfig **)(actorWork + 0x28);
        kindTable = (u8 *)0x080CB2B8;
        configSlot->tableA = ((struct ConfigEntry *)(kindTable + *(s16 *)(actorWork + 0x1C) * 20))->value0;
        (*(struct SpriteConfig **)(actorWork + 0x28))->offset0 = defaultOffsets[0];
        (*(struct SpriteConfig **)(actorWork + 0x28))->offset1 = defaultOffsets[1];
        (*(struct SpriteConfig **)(actorWork + 0x28))->offset2 = defaultOffsets[2];
        (*(struct SpriteConfig **)(actorWork + 0x28))->offset3 = defaultOffsets[3];
        (*(struct SpriteConfig **)(actorWork + 0x28))->tableB =
            ((struct ConfigEntry *)(kindTable + *(s16 *)(actorWork + 0x1C) * 20))->value4;
        (*(struct SpriteConfig **)(actorWork + 0x28))->sprite = spriteId;
    }
}
