extern s32 sub_08005910(s32, s32);
extern void setSlotObjectFlags(void *, s32);
extern void sub_080C31E4(void *, void *, s32);

typedef struct Rec_sub_08026520_state {
    u8 pad0[0x1];
    u8 m1;
    u8 pad2[0x2];
    s32 m4;
} Rec_sub_08026520_state;
typedef struct Rec_sub_08026520_pDC {
    u8 pad0[0x4];
    s32 m4;
    s32 m8;
    s32 mC;
    s32 m10;
    s32 m14;
    s16 m18;
    u16 m1A;
    s32 m1C;
    s32 m20;
    s32 m24;
    s32 m28;
} Rec_sub_08026520_pDC;
typedef struct Rec_sub_08026520_p48 {
    u8 pad0[0x18];
    s32 m18;
    u8 pad1C[0x4C];
    s32 m68;
    s32 m6C;
} Rec_sub_08026520_p48;
typedef struct Rec_sub_08026520_slot {
    u8 pad0[0x19];
    u8 m19;
} Rec_sub_08026520_slot;
/**
 * When the actor is in the expected aim state, initializes a projectile aimed from the actor toward
 * the workspace target, marks slot objects, and advances the script step.
 */
void initActorAimedShot(void *actor)
{
    u8 *actorBytes;
    u8 *work;
    Rec_sub_08026520_state *state;
    Rec_sub_08026520_p48 *aimData;
    Rec_sub_08026520_pDC *projectile;
    u8 *workspace;
    s32 moveSpeed;
    u32 targetYOffset;
    u32 targetXOffset;
    s32 deltaY;
    s32 deltaX;
    s32 angle;
    s32 zero;
    u32 slotOffset;
    Rec_sub_08026520_slot *slotEntry;
    u32 *scriptCallbacks;
    u8 *actorBase;

    actorBase = (u8 *)actor;
    actorBytes = actorBase;
    work = *(u8 **)(actorBytes + 0x3C);
    state = work + 0x34;
    aimData = work + 0x48;
    if (state->m1 == 2 && state->m4 == 1) {
        projectile = work + 0xDC;
        moveSpeed = 0xA0 << 0x0A;
        *(s32 *)projectile = moveSpeed;
        workspace = (u8 *)0x02025FF0;
        targetYOffset = 0x1750;
        deltaY = *(s32 *)(workspace + targetYOffset) - *(s32 *)(work + 0x0C);
        targetXOffset = 0x174C;
        deltaX = *(s32 *)(workspace + targetXOffset) - *(s32 *)(work + 0x08);
        angle = sub_08005910(deltaY, deltaX);
        projectile->m4 = angle;
        zero = 0;
        projectile->m8 = zero;
        projectile->mC = moveSpeed;
        projectile->m10 = zero;
        projectile->m14 = 0x80 << 1;
        projectile->m1C = 0x78;
        projectile->m20 = 0xC0 << 6;
        projectile->m1A = projectile->m1A | 0x18;
        projectile->m18 = zero;
        projectile->m24 = zero;
        projectile->m28 = zero;
        aimData->m68 = *(s32 *)(work + 0x08);
        aimData->m6C = *(s32 *)(work + 0x0C);
        aimData->m18 = 0xC0 << 8;
        setSlotObjectFlags(actorBytes, 0x10);
        slotOffset = (*(s16 *)(actorBytes + 0x22)) * 2;
        slotEntry = (u8 *)(slotOffset + (u32)actorBytes);
        slotEntry->m19 = zero;
        scriptCallbacks = (u32 *)0x08671BB0;
        sub_080C31E4(actorBytes + 0x18, actorBytes + 0x22, *scriptCallbacks);
    }
}
