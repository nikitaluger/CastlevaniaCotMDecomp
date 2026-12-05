extern void advanceAnimTrack(void *, void *);
extern void setObjectAnimation(void *, void *, s32, s32);
extern void setEffectBehavior(s32, s32);
extern void startScriptStep(void *, void *, void *);
extern void *gScriptCmdCallbackTable;

/* Enemy actor step: apply the current animation frame to the sprite, set a
 * behavior byte from an animation-indexed table, and on the animation's end
 * flag switch to frame 0xF, clear the script byte and dispatch the handler. */
void sub_0809A228(void *actor)
{
    u8 *self = (u8 *)actor;
    u8 *sprite = *(u8 **)(self + 0x38);
    u8 *work = *(u8 **)(self + 0x3C);
    u8 *anim = work + 0x34;
    u8 *state = work + 0x48;
    s32 table;
    s32 entryIndex;
    s32 tableBase;
    s16 animIndex;
    u16 behavior;
    u16 *entry;

    advanceAnimTrack(sprite, anim);
    table = *(s32 *)(anim + 0x08);
    animIndex = *(s16 *)(anim + 0x0E);
    entryIndex = (s32)animIndex + (s32)*(u8 *)(anim + 0x01);
    tableBase = *(s32 *)table;
    entry = (u16 *)(entryIndex * 4 + tableBase - 4);
    behavior = entry[1];
    if (behavior == 0x54) {
        setEffectBehavior(*(s32 *)(state + 0x08), 3);
    } else if (behavior == 0x4B) {
        setEffectBehavior(*(s32 *)(state + 0x08), 2);
    } else {
        setEffectBehavior(*(s32 *)(state + 0x08), 0);
    }
    if ((*(u8 *)anim & 2) != 0) {
        setObjectAnimation(sprite, anim, 0xF, 0);
        setEffectBehavior(*(s32 *)(state + 0x08), 0);
        animIndex = *(s16 *)(self + 0x22);
        self[animIndex * 2 + 0x19] = 0;
        {
            void **handlerTable = &gScriptCmdCallbackTable;
            startScriptStep(self + 0x18, self + 0x22, *handlerTable);
        }
    }
}
