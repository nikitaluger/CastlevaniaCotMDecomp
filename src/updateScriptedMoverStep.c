extern void setAnimationFrame(void *, void *, s32, s32);
extern void setPolarOffset(void *, s32, s32);
extern s32 getSpriteFacingSign(void *);
extern s32 sub_080C31E0(s32, s32);
extern void invokeScriptStep(void *, void *, u32);

/**
 * Scripted mover step: advances animation and a countdown; on expiry picks a
 * launch speed from facing, fires the script callback, otherwise advances a
 * phase value and updates vertical velocity from a trig table.
 */
void updateScriptedMoverStep(void *actor) {
    void *sprite;
    void *body;
    u8 *moveState;
    u8 *animData;
    u32 remaining;
    s32 facing;

    sprite = *(void **)((u8 *)actor + 0x38);
    body = *(void **)((u8 *)actor + 0x3C);
    animData = (u8 *)body + 0x34;
    moveState = (u8 *)body + 0x48;
    setAnimationFrame(sprite, animData, 0, 1);
    remaining = *(u16 *)(moveState + 0xC) - 1;
    *(u16 *)(moveState + 0xC) = remaining;
    if ((s32)(remaining << 16) < 0) {
        s32 speed;
        u32 *callbacks;
        facing = getSpriteFacingSign(sprite);
        speed = 0;
        if (facing <= 0)
            speed = 0x8000;
        *(u32 *)(moveState + 8) = speed;
        setPolarOffset(body, speed, 0x28000);
        *(u8 *)((u8 *)actor + ((s32)*(s16 *)((u8 *)actor + 0x22) * 2) + 0x19) = 0;
        callbacks = (u32 *)0x08671BB0;
        invokeScriptStep((u8 *)actor + 0x18, (u8 *)actor + 0x22, *callbacks);
    } else {
        u32 phase;
        u32 *table;
        phase = (*(u32 *)(moveState + 4) + 0x800) & 0xFFFF;
        *(u32 *)(moveState + 4) = phase;
        table = (u32 *)0x08671BFC;
        *(u32 *)((u8 *)body + 0x14) = (sub_080C31E0(phase, *table) << 1) + *(u32 *)moveState - *(u32 *)((u8 *)body + 0xC);
    }
}
