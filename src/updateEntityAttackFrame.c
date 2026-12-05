extern void setAnimationFrame(void *, void *, s32, s32);
extern s32 getSpriteFacingSign(void *);
extern void sub_0805B2B8(s32, s32);
extern u32 scaleByRandom(u32);
extern void _call_via_r3(void *, void *, s32, void *);
extern void *gScriptStepCallbacks;

/* Sets attack animation frame 5, spawns a helper projectile on frame 6 completion, and advances the script when the animation flags it. */ void updateEntityAttackFrame(void *arg0) {
    u8 *entity = (u8 *)arg0;
    u8 *gfx = *(u8 **)(entity + 0x38);
    u8 *work = *(u8 **)(entity + 0x3C);
    u8 *anim = work + 0x34;
    u8 *bounds = work + 0x48;

    setAnimationFrame(gfx, anim, 5, 0);
    if (*(u8 *)(anim + 1) == 6 && *(s32 *)(anim + 4) == 1) {
        if (getSpriteFacingSign(gfx) < 0) {
            sub_0805B2B8(*(s32 *)(work + 8) + 0xFFF40000, *(s32 *)(work + 0xC) + 0xFFFE0000);
        } else {
            sub_0805B2B8(*(s32 *)(work + 8) + 0xC0000, *(s32 *)(work + 0xC) + 0xFFFE0000);
        }
    }
    if ((*(u8 *)anim & 2) != 0) {
        *(u16 *)bounds = (u16)(scaleByRandom(0x259) + 0x4B0);
        if (getSpriteFacingSign(gfx) > 0) {
            *(s32 *)(work + 0x10) = 0x6000;
        } else {
            *(s32 *)(work + 0x10) = 0xFFFFA000;
        }
        {
            s32 z = *(s16 *)(entity + 0x22);
            *(u8 *)(entity + z * 2 + 0x19) = 0;
        }
        {
            void **fn = &gScriptStepCallbacks;
            _call_via_r3(entity + 0x18, entity + 0x22, 0, *fn);
        }
    }
}
