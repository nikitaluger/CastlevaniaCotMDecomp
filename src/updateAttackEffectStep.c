extern void stepAnimationTrack(void *, void *);
extern void advanceMotion(void *, s32);
extern s32 updateObjectDisplayState(void *, void *);
extern void setAttackHitbox(void *, void *);
extern s32 _call_via_r1(void *, s32);
extern u8 gCameraState[];
extern u8 gMainWorkspace[];
extern u32 gAttackHandlerTable[];

/* Small flag pair at parent+0x28; bit 0 is flagged on entry. */
struct FlagPair { u8 unused; u8 flag; };

/* One frame of an attack entity: flag entry on the parent, dispatch a state
 * handler from gAttackHandlerTable by step index, run animation/motion unless
 * disabled, set the child's attack hitbox, then snap the child's screen
 * position to the parent minus camera. */
void updateAttackEffectStep(u8 *self)
{
    u8 *child;
    u8 *parent;
    u8 *parentAnim;
    struct FlagPair *parentFlag;
    u8 *stepSlotPtr;
    u8 *cameraBase;
    u8 *camXTable;
    u8 *cameraIndexPtr;
    u32 cameraOffset;
    u32 camX;
    u32 camY;
    u32 effectIdx;
    u8 *effectIdxTable;
    s32 stepOffset;

    child = *(u8 **)(self + 0x38);
    parent = *(u8 **)(self + 0x3C);
    parentAnim = parent + 0x34;
    parentFlag = *(struct FlagPair **)(parent + 0x28);
    parentFlag->flag |= 1;

    if (updateObjectDisplayState(child, parent) != 0) goto common;

    *(u32 *)(self + 0x14) = (u32)gAttackHandlerTable;
    *(u16 *)(self + 0x22) = *(u16 *)(self + 0x22) + 1;
    stepSlotPtr = (u8 *)((u32)(*(s16 *)(self + 0x22)) * 2 + (u32)self);
    *(u8 *)(stepSlotPtr + 0x19) = *(u8 *)(stepSlotPtr + 0x19) + 1;
    stepOffset = *(s16 *)(self + 0x22) * 2;
    effectIdxTable = self;
    effectIdxTable += 0x18;
    effectIdx = *(u8 *)((u32)effectIdxTable + (u32)stepOffset);
    _call_via_r1((void *)self, *(u32 *)(*(u32 *)(self + 0x14) + effectIdx * 4));
    *(u16 *)(self + 0x22) = *(u16 *)(self + 0x22) - 1;
    if ((*(u16 *)(self + 2) & 0x8000) != 0) return;
    stepAnimationTrack(child, parentAnim);
    advanceMotion(parent, 0);

common:
    setAttackHitbox(child, parent);

    cameraBase = gCameraState;
    cameraIndexPtr = gMainWorkspace;
    cameraIndexPtr += 0x18A8;
    cameraOffset = ((u32)*cameraIndexPtr + 1) * 0x40;
    camXTable = cameraBase + 0x1278;
    camX = *(u32 *)(camXTable + cameraOffset);
    *(u32 *)(child + 0x14) = *(u32 *)(parent + 8) - ((camX + 0x8000) & 0xFFFF0000);
    cameraOffset = ((u32)*cameraIndexPtr + 1) * 0x40;
    cameraBase += 0x127C;
    camY = *(u32 *)(cameraBase + cameraOffset);
    *(u32 *)(child + 0x18) = *(u32 *)(parent + 0xC) - ((camY + 0xFFFF8000) & 0xFFFF0000);
}
