s32 isOutsideCameraBounds(s32, s32);
s32 updateObjectDisplayState(void *, void *);
void stepAnimationTrack(void *, void *);
void advanceMotion(void *, s32);
void sub_080C31E0(void *, s32);
extern u8 gCameraState[];
extern u8 gMainWorkspace[];

/* Contact flags hung off the actor at +0x28. */
struct ScriptContact { u8 unused; u8 flag; };

/* One update tick for a scripted entity: cull the actor when it leaves the
 * view, dispatch the current script step, then sync the sprite to the actor. */
/* Runs one tick of a scripted entity: marks contact, culls if off-screen, runs script steps, then syncs sprite position from actor using camera scroll. */ void tickScriptedEntityCameraSync(void *entity)
{
    void *spriteObj;
    void *actorObj;
    void *animState;
    struct ScriptContact *contactFlags;
    u8 *unusedPtr;
    spriteObj = *(void **)((u8 *)entity + 0x38);
    actorObj = *(void **)((u8 *)entity + 0x3C);
    animState = (u8 *)actorObj + 0x34;
    contactFlags = *(struct ScriptContact **)((u8 *)actorObj + 0x28);
    contactFlags->flag |= 1;
    if (isOutsideCameraBounds(*(s32 *)((u8 *)actorObj + 8), *(s32 *)((u8 *)actorObj + 0xC)) == 1) {
        sub_080C31E0(entity, *(s32 *)((u8 *)entity + 0x24));
        return;
    }
    if (updateObjectDisplayState(spriteObj, actorObj) == 0) {
        /* 0x0866E714 is this entity's script-step callback table. */
        *(u32 *)((u8 *)entity + 0x14) = 0x0866E714;
        *(u16 *)((u8 *)entity + 0x22) = *(u16 *)((u8 *)entity + 0x22) + 1;
        {
            u8 *step = (u8 *)((s16)(*(u16 *)((u8 *)entity + 0x22)) * 2 + (u32)entity);
            step[0x19] = step[0x19] + 1;
        }
        {
            s32 stepOffset = (s16)(*(u16 *)((u8 *)entity + 0x22)) * 2;
            u8 *stepBase = (u8 *)entity;
            u8 stepId;
            stepBase += 0x18;
            stepBase += stepOffset;
            stepId = *stepBase;
            sub_080C31E0(entity, *(s32 *)(*(u32 *)((u8 *)entity + 0x14) + (u32)(stepId * 4)));
        }
        *(u16 *)((u8 *)entity + 0x22) = *(u16 *)((u8 *)entity + 0x22) - 1;
        if (*(u16 *)((u8 *)entity + 2) & 0x8000)
            return;
        stepAnimationTrack(spriteObj, animState);
        advanceMotion(actorObj, 0);
    }
    {
        u8 *scrollBase = gCameraState;
        u8 *sceneBase = gMainWorkspace;
        u32 scrollIdx;
        u8 *baseX;
        u8 *baseY;
        sceneBase += 0x18A8;
        scrollIdx = ((u32)*sceneBase + 1) * 0x40;
        baseX = scrollBase + 0x1278;
        *(u32 *)((u8 *)spriteObj + 0x14) = *(u32 *)((u8 *)actorObj + 8) - ((*(s32 *)(baseX + scrollIdx) + 0x8000) & 0xFFFF0000);
        scrollIdx = ((u32)*sceneBase + 1) * 0x40;
        baseY = scrollBase + 0x127C;
        *(u32 *)((u8 *)spriteObj + 0x18) = *(u32 *)((u8 *)actorObj + 0xC) - ((*(s32 *)(baseY + scrollIdx) + 0xFFFF8000) & 0xFFFF0000);
    }
}
