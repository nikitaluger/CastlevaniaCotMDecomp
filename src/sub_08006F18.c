extern void updateObjectTree(void *objectList);
extern void updatePaletteDmaForMenuState(void);
extern void invokeScriptStep(void *, void *, s32);
extern u32 gMainWorkspace[];
extern s32 gScriptCallbackTable;

/* Finishes a stage/room: frees the two child-object lists, bumps the room
 * counter, and once the actor has no children left runs the palette/screen
 * transition, clears the script action byte and advances the script. */
void sub_08006F18(void *arg0)
{
    u8 *self = (u8 *)arg0;
    u32 offListA = 0x1854;
    u32 offListB = 0x1860;
    u32 offCounter = 0x1894;
    void *child;

    updateObjectTree(*(void **)((u8 *)gMainWorkspace + offListA));
    updateObjectTree(*(void **)((u8 *)gMainWorkspace + offListB));
    *(u32 *)((u8 *)gMainWorkspace + offCounter) += 1;

    child = *(void **)(self + 0x30);
    if (child == 0) {
        s32 zero = 0;
        s32 *advanceTable;
        updatePaletteDmaForMenuState();
        *(u8 *)(self + (*(s16 *)(self + 0x22) * 2) + 0x19) = zero;
        advanceTable = &gScriptCallbackTable;
        invokeScriptStep(self + 0x18, self + 0x22, *advanceTable);
    }
}
