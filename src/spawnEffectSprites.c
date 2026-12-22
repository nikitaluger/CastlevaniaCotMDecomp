extern void spawnEffectObjects(u32 count, u16 *spriteAttrs, u8 paramX, u8 paramY, s32 x, s32 y, s32 arg6, s32 arg7);

struct SpawnOffset {
    s32 dx;
    s32 dy;
    s32 param0;
    s32 param1;
};
struct SpawnParam {
    u8 x;
    u8 y;
};

extern struct SpawnOffset effectSpawnOffsetTable[];
extern struct SpawnParam effectSpawnParamTable[];

/* Spawn a pair of effect objects at a table-defined offset from the source,
 * mirroring the x offset when the sprite is flipped, and note the source's
 * current state on the emitter. */
void spawnEffectSprites(u16 *spriteAttrs, void *source, void *emitter)
{
    struct SpawnOffset *offset;
    s32 dx;

    if (spriteAttrs[1] & 0x10) {
        dx = -effectSpawnOffsetTable[*(u8 *)((u8 *)emitter + 4)].dx;
        offset = effectSpawnOffsetTable;
    } else {
        dx = effectSpawnOffsetTable[*(u8 *)((u8 *)emitter + 4)].dx;
        offset = effectSpawnOffsetTable;
    }
    if (*(s32 *)((u8 *)source + 0x18) != (s32)*(s16 *)((u8 *)emitter + 0)) {
        u8 paramIndex;
        u8 paramX;
        u8 paramY;
        u8 *paramBytes;

        paramIndex = *(u8 *)((u8 *)emitter + 4);
        paramBytes = (u8 *)effectSpawnParamTable;
        paramX = paramBytes[paramIndex * 2];
        paramBytes = paramBytes + 1;
        paramY = paramBytes[paramIndex * 2];
        spawnEffectObjects(2, spriteAttrs, paramX, paramY,
            *(s32 *)((u8 *)source + 8) + dx,
            *(s32 *)((u8 *)source + 0xC) + effectSpawnOffsetTable[*(u8 *)((u8 *)emitter + 4)].dy,
            effectSpawnOffsetTable[*(u8 *)((u8 *)emitter + 4)].param0,
            effectSpawnOffsetTable[*(u8 *)((u8 *)emitter + 4)].param1);
        *(u16 *)((u8 *)emitter + 0) = (u16)*(s32 *)((u8 *)source + 0x18);
    }
}
