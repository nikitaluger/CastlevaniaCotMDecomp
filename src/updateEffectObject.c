s32 effectGfxAvailable(s16);
void expireEffectFlag2(u8 *, s32 *, s32 *);
void expireEffectFlag3(u8 *, s32 *, s32 *);

struct S_02025FF0 { u8 _0x000[0x189C]; u32 w; };
extern struct S_02025FF0 gMainWorkspace;

/* Update an entity's sprite attribute from its kind and countdown, clear a
 * flag on two related objects, then either report it available or run the
 * matching timed-cleanup helper. */
/* Update an effect object's sprite attribute from its kind and countdown, clear a flag on its two linked objects, then report it available or run its timed-flag expiry helper */ s32 updateEffectObject(u16 *spriteAttr, u8 *entity, u8 *linked1, u8 *linked2, s32 *held1, s32 *held2) {
    if (*(u16 *)(entity + 0) & 1) return 0;
    if (*(u16 *)(entity + 0) & 0xC) {
        if (*(u16 *)(entity + 0) & 4) {
            if (*(s16 *)(entity + 0x1E) > 0x3C || !(gMainWorkspace.w & 2)) {
                *(u16 *)(spriteAttr + 0) = (*(u16 *)(spriteAttr + 0) & 0xFFF) | 0xD000;
            }
        } else {
            if (*(s16 *)(entity + 0x1E) > 0x3C || !(gMainWorkspace.w & 2)) {
                *(u16 *)(spriteAttr + 0) = (*(u16 *)(spriteAttr + 0) & 0xFFF) | 0xC000;
            }
        }
        if (linked1 != 0) {
            linked1[1] &= 0xFE;
        }
        if (linked2 != 0) {
            linked2[1] &= 0xFE;
        }
    }
    if (effectGfxAvailable(*(s16 *)(entity + 0x1C)) == 1) {
        return 1;
    }
    if (*(u16 *)(entity + 0) & 0xC) {
        if (*(u16 *)(entity + 0) & 4) {
            expireEffectFlag2(entity, held1, held2);
        } else {
            expireEffectFlag3(entity, held1, held2);
        }
        return 1;
    }
    return 0;
}
