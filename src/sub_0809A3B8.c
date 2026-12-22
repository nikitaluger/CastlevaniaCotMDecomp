/* AI script step: pose the sprite at frame 0, set a flag on the effect and clear
 * one of its fields, reset this entity's sequence timer, then dispatch the next
 * script callback from the table at 0x08671BB0. */
extern void forceAnimationFrame(s32, void *, s32, s32);
extern void setPartsOneShotSignalFlag(s32);
extern void setEffectBehavior(s32, s32);
extern void invokeScriptStep(void *, void *, s32);

void sub_0809A3B8(void *entity)
{
    s32 sprite = *(s32 *)((u8 *)entity + 0x38);
    void *state = *(void **)((u8 *)entity + 0x3C);
    void *anim = (u8 *)state + 0x34;
    void *fx = (u8 *)state + 0x48;
    s32 *scriptCb;
    forceAnimationFrame(sprite, anim, 0, 0);
    setPartsOneShotSignalFlag(*(s32 *)((u8 *)fx + 0x14));
    setEffectBehavior(*(s32 *)((u8 *)fx + 0x08), 0);
    *(u8 *)((u8 *)entity + ((s32)*(s16 *)((u8 *)entity + 0x22) * 2) + 0x19) = 0;
    scriptCb = (s32 *)0x08671BB0;
    invokeScriptStep((u8 *)entity + 0x18, (u8 *)entity + 0x22, *scriptCb);
}
