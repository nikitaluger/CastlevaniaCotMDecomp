extern s32 signOf(s32);
extern s32 getSpriteFacingSign(void *);
extern void invokeScriptStep(void *, void *, u32);

struct SpriteAttrs { u8 pad[2]; u16 flags; };

/** Script step handler for an actor: at step 3 it mirrors the sprite to face
 *  its target, then applies a fast horizontal speed from the facing, counts
 *  the step down and restarts the 5-step cycle when it expires, advancing the
 *  actor's script. */
void updateActorMotionStep(void *actor) {
    u8 *self = (u8 *)actor;
    u8 *sprite = *(u8 **)(self + 0x38);
    int zero;
    u8 *state = *(u8 **)(self + 0x3C);
    u8 *step = state + 0x48;
    u8 zero8;
    s32 remaining;
    s32 *callbackTable;
    if (*(s16 *)(step + 0x16) == 3) {
        {
            struct SpriteAttrs *attrs = (struct SpriteAttrs *)sprite;
            if (signOf(*(s32 *)(state + 8)) > 0)
                attrs->flags |= 0x10;
            else
                attrs->flags &= 0xFFEF;
        }
    }
    zero = 0;
    if (getSpriteFacingSign(sprite) > zero)
        *(s32 *)(state + 0x10) = 0xC0 << 11;
    else
        *(s32 *)(state + 0x10) = (s32)0xFFFA0000;
    remaining = *(u16 *)(step + 0x16) - 1;
    zero8 = zero;
    *(u16 *)(step + 0x16) = remaining;
    if ((remaining << 16) < 0) {
        *(u16 *)(step + 0x16) = 5;
        *(s32 *)(state + 0x14) = zero8;
        *(s32 *)(state + 0x10) = zero8;
        *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
        callbackTable = (s32 *)0x08671BB0;
        invokeScriptStep(self + 0x18, self + 0x22, (u32)*callbackTable);
    }
}
