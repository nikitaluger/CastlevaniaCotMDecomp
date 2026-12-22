void updateProjectileOffset(void *, void *);
void sub_080BE810(s32, s32, s32, s32);
void invokeScriptStep(void *, void *, s32);
extern s32 gScriptCallbackTable;

/* Place an effect's sprite part: let the owner bob, offset the part from the
 * owner's position by the side-dependent entry of the 0x08102EEC offset table
 * (mirrored by the subject's facing), advance the part's animation frame, and
 * when the step's phase byte reaches 0x4B clear it and move to the next step. */
/**
 * Position an effect's sprite part each frame: update the owner's motion, offset the part from the
 * owner's position by the side- and facing-scaled entry of the 0x08102EEC offset table, set the part's
 * transform and advance its z offset. When the step's phase byte reaches 0x4B, reset it and advance
 * the script.
 */
void updateEffectPart(void *arg0) {
    u8 *actor = (u8 *)arg0;
    u8 *effect = *(u8 **)(actor + 0x3C);
    u8 *control = effect + 0x48;
    u8 *source = *(u8 **)(actor + 0x4C);
    s32 side;
    u8 *offsetTable;
    s32 x;
    s32 y;
    s32 *scriptTable;

    updateProjectileOffset(effect, control);
    side = *(s32 *)(control + 0x4C) & 1;
    offsetTable = (u8 *)0x08102EEC;
    side = side << 3;
    x = *(s32 *)(effect + 0x08) + *(s32 *)(offsetTable + side) * (s32)*(s8 *)(source + 0x35);
    offsetTable += 4;
    y = *(s32 *)(effect + 0x0C) + *(s32 *)(offsetTable + side);
    sub_080BE810(*(s32 *)(control + 0x2C), x, y, *(s32 *)(control + 0x58));
    *(s32 *)(control + 0x58) += *(s32 *)(control + 0x50);
    if (*(u8 *)(actor + *(s16 *)(actor + 0x22) * 2 + 0x19) == 0x4B) {
        *(u8 *)(actor + *(s16 *)(actor + 0x22) * 2 + 0x19) = 0;
        scriptTable = &gScriptCallbackTable;
        invokeScriptStep(actor + 0x18, actor + 0x22, *scriptTable);
    }
}
