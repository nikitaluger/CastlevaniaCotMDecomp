extern void sub_080C31E0(void *, void *);
extern void invokeScriptStep(void *, void *, void *);

/* Low part of the main game state: current scene index and the scene's data
 * pointers/cursors. */
struct S_02025FF0_Low {
    u8 _pad[0x10];
    u32 sceneIndex;
    u32 sceneCursor;
    u32 sceneData;
    u32 sceneEnd;
};
extern struct S_02025FF0_Low gMainWorkspace;
extern s32 gSceneDataBlocks[]; /* per-scene data block pointers */
extern void *gScriptCallbackTable;

/* Script step: switch to the data block of the current scene, reset the scene
 * cursors and the actor's position, then advance the entity's script and tail
 * dispatch the handler for the new step. */
/**
 * Script step used when entering a scene: points the main workspace at the current scene's data block,
 * clears its cursors and the actor's position, then resets the entity's step counter, advances the
 * script and tail-dispatches the handler for the new step.
 */
void beginSceneScriptStep(u8 *entity) {
    u8 *actor = *(u8 **)(entity + 0x6C);
    u32 off, off2;
    u8 opcode;
    u8 *stepPtr;

    gMainWorkspace.sceneCursor = 0;
    gMainWorkspace.sceneEnd = 0;
    gMainWorkspace.sceneData = gSceneDataBlocks[gMainWorkspace.sceneIndex - 1];
    *(u32 *)(actor + 4) = 0;

    off = *(s16 *)(entity + 0x22);
    off <<= 1;
    off += (u32)entity;
    *(u8 *)(off + 0x19) = 0;

    {
        void **fnaddr = &gScriptCallbackTable;
        stepPtr = entity + 0x18;
        invokeScriptStep(stepPtr, entity + 0x22, *fnaddr);
    }

    off2 = *(s16 *)(entity + 0x22);
    off2 <<= 1;
    off2 += (u32)entity;
    opcode = *(u8 *)(off2 + 0x19);
    *(u8 *)(off2 + 0x19) = opcode + 1;

    off = *(s16 *)(entity + 0x22);
    stepPtr = stepPtr + off * 2;
    opcode = *stepPtr;
    sub_080C31E0(entity, *(void **)(*(u8 **)(entity + 0x14) + opcode * 4));
}
