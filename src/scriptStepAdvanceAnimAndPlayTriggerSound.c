typedef s32 M2C_UNK;
M2C_UNK sub_08005E80(s32);
M2C_UNK setObjectAnimation(s32, s32, s32, s32);
M2C_UNK advanceAnimTrack(s32, s32);
M2C_UNK invokeScriptStep(void *, void *, s32);

/* A frame-table entry is 4 bytes; its property word lives at offset +2. */
struct FrameProp { u8 _pad[2]; u16 value; };
struct FramePropVol { u8 _pad[2]; volatile u16 value; };

/* The action's fixed frame, the property that fires the sound, and its SFX id. */
#define ACTION_FRAME    0x3B
#define TRIGGER_PROP    0x28
#define ACTION_SFX      0x18B
#define ANIM_BUSY_FLAG  2

#define FRAME_ADDR(anim, tbl) \
    ((((*(s16 *)((s8 *)(anim) + 0xE) + *(u8 *)((s8 *)(anim) + 1)) * 4) + *(tbl)) - 4)
#define FRAME_PROP(anim, tbl)     (((struct FrameProp *)FRAME_ADDR(anim, tbl))->value)
#define FRAME_PROP_NOW(anim, tbl) (((struct FramePropVol *)FRAME_ADDR(anim, tbl))->value)

/**
 * Script step: set animation to fixed frame 0x3B, advance one tick, play sound
 * 0x18B when frame trigger marker 0x28 appears, and invoke the script callback
 * while the animation busy flag is set.
 */
void scriptStepAdvanceAnimAndPlayTriggerSound(void *entity)
{
    s32 sprite;
    u16 propBefore;
    s32 animDesc;
    u16 propAfter;
    s32 *frameTable;
    int scriptCallbacks;

    sprite = *((s32 *)(((s8 *)entity) + 0x38));
    animDesc = *((s32 *)(((s8 *)entity) + 0x3C)) + 0x34;
    frameTable = *(s32 **)((s8 *)animDesc + 8);
    propBefore = FRAME_PROP(animDesc, frameTable);
    setObjectAnimation(sprite, animDesc, ACTION_FRAME, 0);
    advanceAnimTrack(sprite, animDesc);
    frameTable = *(s32 **)((s8 *)animDesc + 8);
    propAfter = FRAME_PROP_NOW(animDesc, frameTable);
    if (propBefore != propAfter && propAfter == TRIGGER_PROP) {
        sub_08005E80(ACTION_SFX);
    }
    if (ANIM_BUSY_FLAG & *((u8 *)((s8 *)animDesc + 0))) {
        *((s8 *)(((s8 *)(((*((s16 *)(((s8 *)entity) + 0x22))) * 2) + entity)) + 0x19)) = 0;
        scriptCallbacks = 0x08671BB0;
        invokeScriptStep(entity + 0x18, entity + ((unsigned int)0x22), *((s32 *)scriptCallbacks));
    }
}
