/* Refresh an actor's composite parts and facing: on a long timeout or a
 * camera-relative facing change, reset the current script step and dispatch a
 * facing command through the script step callbacks. */
void spawnTimedRandomEffect(u8, void *);
void updateTargetFlagTimer(void *);
void buildCompositeParts(void *, void *, void *);
void sub_080ACCA4(s32, void *, void *, void *);
s32 absXFromFocus(s32);
s32 signOf(s32);
void _call_via_r3(void *, void *, s32, s32);

struct S_02025FF0 {
    u8 pad[0x1750];
    s32 focusY;
};
extern struct S_02025FF0 gMainWorkspace;

void updateActorFacingStep(u8 *actor)
{
    u8 *gfx;
    u8 *work;
    u8 *state;
    u8 *parts;
    u8 **src;
    u32 *dst;
    s32 *callbackSlot;
    s32 *callbackSlotAlt;
    u32 facingTimer;
    s32 direction;
    u32 i;

    gfx = *(u8 **)(actor + 0x38);
    work = *(u8 **)(actor + 0x3c);
    state = work + 0x48;
    spawnTimedRandomEffect(*(u8 *)(work + 0x244), work + 0x68);
    updateTargetFlagTimer(work + 0x68);
    parts = work + 0x98;
    buildCompositeParts(gfx, work, parts);
    sub_080ACCA4(0, gfx, work, parts);
    sub_080ACCA4(1, gfx, work, parts);

    facingTimer = *(u32 *)(state + 0x3c);
    facingTimer++;
    *(u32 *)(state + 0x3c) = facingTimer;
    if (facingTimer <= 480) goto facing;

    *(u32 *)(state + 0x3c) = 0;
    i = 0;
    callbackSlot = (s32 *)SCRIPT_STEP_CALLBACK_TABLE;
    gfx = actor + 0x18;
    state = actor + 0x22;
    parts += 0xc;
    src = (u8 **)parts;
    dst = (u32 *)(work + 0x88);
    for (; i < 2; i++) {
        u8 *p = *src++;
        *dst++ = *(u32 *)(p + 0x5c);
    }
    *(u8 *)(actor + *(s16 *)(actor + 0x22) * 2 + 0x19) = 0;
    do { _call_via_r3(gfx, state, 6, *callbackSlot); } while (0);
    return;

facing:
    if (absXFromFocus(*(s32 *)(work + 8)) > 0x003FFFFF) goto shared;
    direction = signOf(*(s32 *)(work + 8));
    if ((*(u16 *)(gfx + 2) & 0x10) != 0) {
        if (direction == 1) goto check_global;
        goto shared;
    } else {
        if (direction != -1) goto shared;
    }
check_global:
    if (*(s32 *)(work + 0xc) + (s32)0xFFE00000 >= gMainWorkspace.focusY) goto shared;
    *(u8 *)(actor + *(s16 *)(actor + 0x22) * 2 + 0x19) = 0;
    {
        s32 **slot = (s32 **)SCRIPT_STEP_CALLBACK_TABLE;
        _call_via_r3(actor + 0x18, actor + 0x22, 4, *slot);
    }
    return;

shared:
    if (*(s8 *)(state + 0x1d) == (s32)signOf(*(s32 *)(work + 8))) return;
    *(u8 *)(actor + *(s16 *)(actor + 0x22) * 2 + 0x19) = 0;
    callbackSlotAlt = (s32 *)SCRIPT_STEP_CALLBACK_TABLE;
    _call_via_r3(actor + 0x18, actor + 0x22, 5, *callbackSlotAlt);
}
