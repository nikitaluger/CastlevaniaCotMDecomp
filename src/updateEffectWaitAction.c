/*
 * Actor script step: refresh a sprite attribute from the work state, set a
 * sprite flag when the actor's own flag byte is nonzero, and when the watched
 * sub-object signals clear, write two part fields, advance the script, then
 * switch the actor to the script's next state.
 */
extern void setSpriteFacingToTarget(void *, void *);
extern s32 isEffectPartIdle(s32);
extern void sub_080C31E0(void *, s32);
extern void invokeScriptStep(void *, void *, s32);

#define ATTR_FLAG  0x40
#define PART_VALUE 5

/**
 * Script action handler for an effect: aims the sprite at the effect's target, sets the sprite
 * attribute flag when the actor's flag byte is set, and once the effect part is idle writes its part
 * fields, dispatches the script callback, then invokes the next script command's handler.
 */
void updateEffectWaitAction(void *entity) {
    u8 *self = entity;
    u8 *sprite = *(u8 **)(self + 0x38);
    u8 *effect = *(u8 **)(self + 0x3C);   /* reused below for the script address */
    u8 *partInfo = effect + 0x48;

    setSpriteFacingToTarget(sprite, *(void **)(effect + 0x08));
    if (*(u8 *)(self + 0x4C) != 0) {
        u8 *spriteAttr = (u8 *)(sprite + 0x2A);
        s32 attrFlags = ATTR_FLAG | *spriteAttr;
        *spriteAttr = (u8)attrFlags;
    }
    if (isEffectPartIdle(*(s32 *)(effect + 0x48)) != 0) {
        u8 *part = *(u8 **)(effect + 0x28);
        u8 clearedCommand = 0;
        u8 partPhase = PART_VALUE;
        *(part + 1) = partPhase;
        *(u8 *)(*(u32 *)(partInfo + 0x04) + 1) = partPhase;
        *(u8 *)(self + (*(s16 *)(self + 0x22)) * 2 + 0x19) = clearedCommand;
        {
            s32 *scriptTable = (s32 *)0x08671BB0;
            effect = self + 0x18;
            invokeScriptStep(effect, self + 0x22, *scriptTable);
        }
        ((u8 *)(self + (*(s16 *)(self + 0x22)) * 2))[0x19]++;
        effect += (*(s16 *)(self + 0x22)) * 2;
        sub_080C31E0(self, *(s32 *)(*(u32 *)(self + 0x14) + *(u8 *)effect * 4));
    }
}
