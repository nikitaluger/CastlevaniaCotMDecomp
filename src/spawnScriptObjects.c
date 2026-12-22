extern void allocWorkSlot(void *, s32, s32, s32);
extern void *spawnObject(s32, s32);
extern void sub_080C31E0(void *, s32);
extern void invokeScriptStep(void *, void *, s32);
extern s32 gActiveObjectPoolHead;
extern u16 gObjCount;
extern s32 gScriptCallbackTable;
extern u8 releaseScriptObject[];

/* One pending spawn from a script command: the work-slot kind and the
 * 12-byte command node that describes the object to create. */
typedef struct ScriptSpawnEntry {
    u16 kind;   /* +0x0: work-slot kind (8) */
    u16 pad;    /* +0x2 */
    void *node; /* +0x4: command node */
} ScriptSpawnEntry;

/* Per-actor spawn list: header, the entries copied from the command node
 * stream, and how many entries are valid. */
typedef struct ScriptSpawnList {
    u32 hdr0;                    /* +0x000 */
    u32 hdr4;                    /* +0x004 */
    ScriptSpawnEntry entries[31];/* +0x008 */
    u32 unk100;                  /* +0x100 */
    u32 unk104;                  /* +0x104 */
    s16 count;                   /* +0x108: valid entries */
    s16 unk10A;                  /* +0x10A */
} ScriptSpawnList;

/*
 * Runs the spawn command of the actor's script: copies the command's 12-byte
 * nodes into the actor's spawn list until the terminator node (flag 0x8000),
 * creates one object per entry, attaches the node to the object's work area
 * and installs releaseScriptObject as its destructor, then advances the
 * script step and dispatches the next command handler.
 */
void spawnScriptObjects(void *arg0)
{
    s32 *activeId;
    u16 *objCount;
    u8 *self = (u8 *)arg0;
    ScriptSpawnList *list = (ScriptSpawnList *)*(u8 **)(self + 0x3C);
    s32 i = 0;
    u8 *node = *(u8 **)(*(u8 **)list);
    u16 terminator;
    u32 termFlag;
    u32 entryKind;
    u8 *entryCursor;
    if (!(*(u16 *)(node + 0x0A) & 0x8000)) {
        termFlag = 0x8000;
        entryKind = 8;
        terminator = ((u32)termFlag << 16) >> 16;
        entryCursor = (u8 *)list;
        do {
            *(u16 *)(entryCursor + 8) = entryKind;
            *(u8 **)(entryCursor + 0x0C) = node;
            entryCursor += 8;
            i++;
            node += 0x0C;
        } while ((terminator & *(volatile u16 *)(node + 0x0A)) == 0);
    }
    list->count = (s16)i;
    for (i = 0; i < list->count; i++) {
        void *obj;
        activeId = &gActiveObjectPoolHead;
        objCount = &gObjCount;
        node = (u8 *)list->entries[i].node;
        obj = spawnObject(*activeId, *(s16 *)(node + 4));
        if (obj != 0) {
            u8 *p = (u8 *)obj;
            allocWorkSlot(p, 0, 8, 7);
            {
                u8 *workArea = *(u8 **)(p + 0xAC);
                if (workArea == 0) {
                    sub_080C31E0(p, *(s32 *)(p + 0x24));
                    return;
                }
                *(u16 *)workArea = 0;
                *(u8 **)(workArea + 4) = node;
                *objCount = *objCount + 1;
                *(u32 *)(p + 0x24) = (u32)releaseScriptObject;
            }
        }
    }
    {
        u8 *stepBase;
        *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
        {
            u32 *handlerTable = &gScriptCallbackTable;
            stepBase = self + 0x18;
            invokeScriptStep(stepBase, self + 0x22, *handlerTable);
        }
        *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) += 1;
        {
            s32 stepOffset = *(s16 *)(self + 0x22) * 2;
            sub_080C31E0(self, *(s32 *)(*(u8 **)(self + 0x14) + *(u8 *)(stepBase + stepOffset) * 4));
        }
    }
}
