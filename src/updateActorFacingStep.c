void spawnTimedRandomEffect(u8, void *);
void updateTargetFlagTimer(void *);
void buildCompositeParts(void *, void *, void *);
void sub_080ACCA4(s32, void *, void *, void *);
s32 absXFromFocus(s32);
s32 signOf(s32);
void sub_080C31E8(void *, void *, s32, s32);

struct S_02025FF0 {
    u8 pad[0x1750];
    s32 field1750;
};
extern struct S_02025FF0 gMainWorkspace;

void updateActorFacingStep(u8 *arg0)
{
    u8 *gfx;
    u8 *work;
    u8 *state;
    u8 *parts;
    u8 **src;
    u32 *dst;
    s32 *cmdTable;
    s32 *cmdTable_1;
    u32 counter;
    s32 dir;
    u32 i;

    gfx = *(u8 **)(arg0 + 0x38);
    work = *(u8 **)(arg0 + 0x3c);
    state = work + 0x48;
    spawnTimedRandomEffect(*(u8 *)(work + 0x244), work + 0x68);
    updateTargetFlagTimer(work + 0x68);
    parts = work + 0x98;
    buildCompositeParts(gfx, work, parts);
    sub_080ACCA4(0, gfx, work, parts);
    sub_080ACCA4(1, gfx, work, parts);

    counter = *(u32 *)(state + 0x3c);
    counter++;
    *(u32 *)(state + 0x3c) = counter;
    if (counter <= 480) goto facing;

    *(u32 *)(state + 0x3c) = 0;
    i = 0;
    cmdTable = (s32 *)0x08671BD0;
    gfx = arg0 + 0x18;
    state = arg0 + 0x22;
    parts += 0xc;
    src = (u8 **)parts;
    dst = (u32 *)(work + 0x88);
    for (; i < 2; i++) {
        u8 *p = *src++;
        *dst++ = *(u32 *)(p + 0x5c);
    }
    *(u8 *)(arg0 + *(s16 *)(arg0 + 0x22) * 2 + 0x19) = 0;
    do { sub_080C31E8(gfx, state, 6, *cmdTable); } while (0);
    return;

facing:
    if (absXFromFocus(*(s32 *)(work + 8)) > 0x003FFFFF) goto shared;
    dir = signOf(*(s32 *)(work + 8));
    if ((*(u16 *)(gfx + 2) & 0x10) != 0) {
        if (dir == 1) goto check_global;
        goto shared;
    } else {
        if (dir != -1) goto shared;
    }
check_global:
    if (*(s32 *)(work + 0xc) + (s32)0xFFE00000 >= gMainWorkspace.field1750) goto shared;
    *(u8 *)(arg0 + *(s16 *)(arg0 + 0x22) * 2 + 0x19) = 0;
    {
        s32 **slot = (s32 **)0x08671BD0;
        sub_080C31E8(arg0 + 0x18, arg0 + 0x22, 4, *slot);
    }
    return;

shared:
    if (*(s8 *)(state + 0x1d) == (s32)signOf(*(s32 *)(work + 8))) return;
    *(u8 *)(arg0 + *(s16 *)(arg0 + 0x22) * 2 + 0x19) = 0;
    cmdTable_1 = (s32 *)0x08671BD0;
    sub_080C31E8(arg0 + 0x18, arg0 + 0x22, 5, *cmdTable_1);
}
