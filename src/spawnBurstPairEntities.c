struct EffectEntry { void *ptr; u8 rest[4]; };
struct EffectEntryTable { struct EffectEntry entries[0xDF]; };
extern struct EffectEntryTable gActorResourceTable;
s32 stepDelayTimer(void *, void *);
void startEffectTimer(void *, s32, void *);
void applyScrollOffsets(void *, void *);
s32 syncViewPosition(void *, void *);
void resetActionResultState(void *, void *, void *, void *);
void sub_0806C6B0(void *, void *, void *, void *);
void *spawnEntity(void *, s32, s32, s32);
void invokeScriptStep(void *, void *, s32);

/* Spawn a paired burst of objects around an entity using its component data,
   then reset the current script step and advance the command script. */
/* Spawns paired burst entities around the entity, updates timers/state, then advances the action script. */ void spawnBurstPairEntities(void *entity)
{
    void *data;
    void *component;
    void *state;
    void *mainObj;
    void *scriptSteps;
    int zero;
    s32 delta;
    s32 offset;
    s32 count;

    component = *((void **)(((u8 *)entity) + 0x6C));
    data = ((u8 *)component) + 4;
    mainObj = *((void **)(((u8 *)entity) + 0x38));
    state = data;
    if (syncViewPosition(state, state) == 0) {
        resetActionResultState(entity, mainObj, state, state);
        delta = (*((s32 *)(((u8 *)component) + 0x110))) - (*((s32 *)(((u8 *)state) + 4)));
        if (delta < 0) {
            delta += 0xF;
        }
        *((s32 *)(((u8 *)state) + 4)) = (*((s32 *)(((u8 *)state) + 4))) + (delta >> 4);
        applyScrollOffsets(mainObj, state);
        component = ((u8 *)component) + 0x2C;
        if (stepDelayTimer(component, mainObj) == 0) {
            startEffectTimer(component, 0, gActorResourceTable.entries[0xDE].ptr);
            scriptSteps = ((u8 *)entity) + 0x18;
            {
                void *scriptIndex = ((u8 *)entity) + 0x22;
                offset = 0;
                zero = 0;
                count = 7;
                do {
                    void *spawned = spawnEntity(entity, 0x28, 0xA, 0x12);
                    if (spawned != 0) {
                        *((u32 *)(((u8 *)spawned) + 0x7C)) = (u32)offset;
                        *((u32 *)(((u8 *)spawned) + 0x8C)) = 0;
                    }
                    spawned = spawnEntity(entity, 0x28, 0xA, 0x12);
                    if (spawned != 0) {
                        *((u32 *)(((u8 *)spawned) + 0x7C)) = (u32)offset;
                        *((u32 *)(spawned + 0x8C)) = 2;
                    }
                    offset += 0x20;
                    count -= 1;
                } while (count >= 0);
                *((u8 *)(((2 * ((u32)((s16)(*((u16 *)(((u8 *)entity) + 0x22)))))) + ((u32)entity)) + 0x19)) = zero;
                {
                    void **litPtr = (void **)0x08671BB0;
                    invokeScriptStep(scriptSteps, scriptIndex, (s32)(*litPtr));
                }
            }
        }
        sub_0806C6B0(entity, mainObj, data, state);
    }
}
