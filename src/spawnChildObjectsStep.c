/* Script step: allocate six child objects, store their handles in the work
 * object, then advance to the next script step's handler. */
void *spawnChildObject(void);
void sub_080C31E0(void *, void *);
void invokeScriptStep(void *, void *, s32);

struct SpawnWork { u8 pad[0x48]; u32 children[6]; };

/**
 * Script step that spawns this actor's six child objects into its work struct, clears the step flags,
 * then advances the script and dispatches the next step's handler.
 */
void spawnChildObjectsStep(u8 *entity) {
    u8 *scriptEntry;
    s32 *callbackTable;
    struct SpawnWork *work;
    u32 *childSlot;
    u32 childIndex;

    work = (struct SpawnWork *)*(u32 *)(entity + 0x3C);
    childIndex = 0;
    childSlot = work->children;
    do {
        *childSlot++ = spawnChildObject();
        childIndex++;
    } while (childIndex <= 5);
    *(u8 *)(entity + 0x6C) = 0;
    *(u8 *)(entity + *(s16 *)(entity + 0x22) * 2 + 0x19) = 0;
    callbackTable = (s32 *)0x08671BB0;
    scriptEntry = entity + 0x18;
    invokeScriptStep(scriptEntry, entity + 0x22, *callbackTable);
    *(u8 *)(entity + *(s16 *)(entity + 0x22) * 2 + 0x19) += 1;
    scriptEntry += *(s16 *)(entity + 0x22) * 2;
    sub_080C31E0(entity, *(void **)((u8 *)*(u32 *)(entity + 0x14) + *(u8 *)scriptEntry * 4));
}
