s32 sub_080BE58C(void *, s32);
s32 setEffectPartState(s32);
s32 setFadeLevel(s32, s32);
s32 invokeScriptStep(void *, void *, s32);

/* Decrement an effect's fixed-point countdown; when it expires, flag the
 * target sprite, run cleanup, repeat a helper eight times and dispatch the
 * next bytecode script command. */
/**
 * Fade an effect part out: lower its fade level by 0x800 per frame (clamped at zero) and apply it to
 * the fade channel. When the level reaches zero, mark the part finished, spawn eight child effects,
 * clear the entity's script phase byte and advance the script.
 */
void updateFadingEffect(void *entity) {
    s32 fadeLevel;
    u32 i;
    void *effectState;
    void *part;

    effectState = *(s32 *)((u8 *)entity + 0x3C) + 0x48;
    part = *(void **)((u8 *)entity + 0x4C);
    fadeLevel = *(s32 *)((u8 *)effectState + 0x40) + 0xFFFFF800;
    *(s32 *)((u8 *)effectState + 0x40) = fadeLevel;
    if (fadeLevel < 0) {
        *(s32 *)((u8 *)effectState + 0x40) = 0;
    }
    setFadeLevel(*(s32 *)((u8 *)effectState + 0x34), *(s32 *)((u8 *)effectState + 0x40));
    if (*(s32 *)((u8 *)effectState + 0x40) == 0) {
        *(s8 *)((u8 *)part + 0x34) = 1;
        setEffectPartState(*(s32 *)((u8 *)effectState + 0x34));
        i = 0;
        do {
            sub_080BE58C(entity, 0);
            i += 1;
        } while (i <= 7U);
        *(s8 *)((u8 *)((u8 *)entity + (*(s16 *)((u8 *)entity + 0x22)) * 2) + 0x19) = 0;
        invokeScriptStep((u8 *)entity + 0x18, (u8 *)entity + 0x22, *(s32 *)0x08671BB0);
    }
}
