extern s32 sub_08016238(void *);
extern s32 sub_080C31E0(void *, s32);
extern s32 sub_080C31E8(void *, void *, s32, s32);
extern u8 gCameraState[];
extern u8 gMainWorkspace[];
extern u8 D_0866E9C0[];
extern s32 D_08671BDC;

struct HitTarget { u8 pad; u8 hitState; };
struct MotionFlags { u16 bits; };

/* Advance an actor's animation step: mark a collision, dispatch the current
 * sequence entry, then place its screen position relative to the camera. */
/* Advance one scripted-object animation step, run its step handler, and place the sprite camera-relative. */ void updateScriptedObjectAnimStep(u8 *actor) {
    u8 *sprite;
    u8 *work;
    u8 *script;
    u8 *scrollBase;
    u8 *scrollXRow;
    u8 *frameCounterPtr;
    u32 scrollOffset;
    u32 scrollX;
    u32 scrollY;
    u32 opcode;
    s32 stepOffset;
    u8 *stepSlot;
    u8 *prevStep;
    s32 hit;
    s32 *eventCallback;

    sprite = *(u8 **)(actor + 0x38);
    work = *(u8 **)(actor + 0x3C);
    if (sub_08016238(*(u8 **)(work + 0x28)) != 0) {
        ((struct MotionFlags *)work)->bits |= 1;
    }
    hit = *(u16 *)work & 1;
    script = actor + 0x18;
    if (hit) {
        ((struct HitTarget *)(*(u8 **)(work + 0x28)))->hitState = 0;
        stepOffset = *(s16 *)(actor + 0x22) * 2;
        prevStep = (u8 *)((s32)stepOffset + (s32)actor);
        if (*(u8 *)(prevStep + 0x1A) != 1) {
            *(u8 *)(prevStep + 0x1B) = 0;
            eventCallback = &D_08671BDC;
            sub_080C31E8(script, actor + 0x22, 1, *eventCallback);
        }
    }
    *(u32 *)(actor + 0x14) = (u32)D_0866E9C0;
    *(u16 *)(actor + 0x22) = *(u16 *)(actor + 0x22) + 1;
    stepSlot = (u8 *)((u32)(*(s16 *)(actor + 0x22)) * 2 + (u32)actor);
    *(u8 *)(stepSlot + 0x19) = *(u8 *)(stepSlot + 0x19) + 1;
    stepOffset = *(s16 *)(actor + 0x22) * 2;
    opcode = *(u8 *)((u32)script + (u32)stepOffset);
    sub_080C31E0(actor, *(u32 *)(*(u32 *)(actor + 0x14) + opcode * 4));
    *(u16 *)(actor + 0x22) = *(u16 *)(actor + 0x22) - 1;
    if ((*(u16 *)(actor + 2) & 0x8000) != 0) return;
    scrollBase = gCameraState;
    frameCounterPtr = gMainWorkspace;
    frameCounterPtr += 0x18A8;
    scrollOffset = ((u32)*frameCounterPtr + 1) * 0x40;
    scrollXRow = scrollBase + 0x1278;
    scrollX = *(u32 *)(scrollXRow + scrollOffset);
    *(u32 *)(sprite + 0x14) = *(u32 *)(work + 8) - ((scrollX + 0x8000) & 0xFFFF0000);
    scrollOffset = ((u32)*frameCounterPtr + 1) * 0x40;
    scrollBase += 0x127C;
    scrollY = *(u32 *)(scrollBase + scrollOffset);
    *(u32 *)(sprite + 0x18) = *(u32 *)(work + 0xC) - ((scrollY + 0xFFFF8000) & 0xFFFF0000);
}
