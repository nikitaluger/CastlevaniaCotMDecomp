extern void setAnimationFrame(void *, void *, s32, s32);
extern void stepAnimationTrack(void *, void *);
extern void *spawnBudgetedEffect(s32, s32);
extern void _call_via_r3(void *, void *, s32, void *);

struct S_02025FF0_1870 { u8 _0[0x1870]; u32 v; };
extern struct S_02025FF0_1870 gMainWorkspace;
extern u32 gScriptStepCallbacks;

/* Advances a scripted animation step: spawns effect 0x119 at frame 0xA, then counts down and invokes the script-step callback when done. */ void updateScriptedEffectSpawnStep(u8 *script) {
    u8 *sprite;
    u8 *work;
    u8 *animTrack;
    u8 *animFlags;
    void *effect;
    s32 worldX;
    s32 xVelocity;
    s32 countdown;
    s32 zero;
    u8 childId;
    u32 *callback;
    zero = 0;

    do { do { do { sprite = *(u8 **)(script + 0x38); } while (0); } while (0); } while (0);
    do { do { do { work = *(u8 **)(script + 0x3C); } while (0); } while (0); } while (0);
    animTrack = 0x34 + work;
    animFlags = work + 0x48;

    setAnimationFrame(sprite, animTrack, 2, 0);
    stepAnimationTrack(sprite, animTrack);

    if (animFlags[1] == 0 && *(u16 *)(sprite + 0x28) == 0xA) {
        animFlags[1] = 1;
        effect = spawnBudgetedEffect((s32)gMainWorkspace.v, 0x119);
        if (effect != 0) {
            do { childId = *(u8 *)(script + 0x4C); } while (0);
            *(u8 *)((u8 *)effect + 0x4C) = childId;
            worldX = *(s32 *)(work + 8);
            *(s32 *)((u8 *)effect + 0x5C) = worldX + ((*(u16 *)(sprite + 2) & 0x10) ? (0xA0 << 13) : -0x140000);
            *(s32 *)((u8 *)effect + 0x6C) = *(s32 *)(work + 0xC) - 0x130000;
            if ((*(u16 *)(sprite + 2) & 0x10) != 0)
                xVelocity = 0xC0 << 10;
            else
                xVelocity = -0x30000;
            *(s32 *)((u8 *)effect + 0x7C) = xVelocity;
        }
    }

    if (*animTrack & 2) {
        countdown = animFlags[0] - 1;
        zero = 0;
        animFlags[0] = countdown;
        if ((countdown << 24) == 0) {
            *(u8 *)(script + *(s16 *)(script + 0x22) * 2 + 0x19) = zero;
            callback = &gScriptStepCallbacks;
            _call_via_r3(script + 0x18, script + 0x22, 0, (void *)*callback);
        } else {
            animFlags[1] = 0;
            setObjectAnimationFrame(sprite, animTrack, 2, 0);
        }
    }
}
