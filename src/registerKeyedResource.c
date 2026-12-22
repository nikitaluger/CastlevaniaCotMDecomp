extern s32 isIdInRange(s32 id);            /* 1 if id is within [D_02025B7C, D_02025B78) */
extern void *allocPoolCell(u32 payload);     /* allocate a pool list cell  */
extern void listPushFront(void *head, void *payload); /* prepend a cell to *head */
extern void listPushBack(void *head, u32 payload);   /* append a cell to *head   */
extern u8 gCameraState[];                     /* global state, entry list head at +0x550 */
extern u8 D_020223E0[];                     /* list that receives new entries */

/* Register a resource id under a key: find the entry in the global list whose
 * stored key is key+1, tag the id with 0x40000000 (in range) or 0x80000000
 * (out of range), then add the tagged id to that entry's list; if no entry
 * matches, allocate one holding the key and link it into D_020223E0. */
/**
 * Registers a resource id under a key in the game's keyed entry list: finds the entry whose stored key
 * is key+1, tags the id as in-range (0x40000000) or out-of-range (0x80000000), and appends it to that
 * entry's id list; when no entry matches, allocates one holding the key and links it into D_020223E0.
 */
void registerKeyedResource(u32 resourceId, s32 key)
{
    void *entry;
    u32 taggedId = resourceId;
    s32 searchKey = key + 1;
    u8 *gameState = gCameraState;
    s32 entryListOffset = 0xAA;
    void *node;
    entryListOffset <<= 3;
    node = *(void **)(gameState + entryListOffset);

    entry = node;
    if (node != 0) {
        if (*(s32 *)((u8 *)*(void **)((u8 *)node + 4) + 4) != searchKey) {
            do {
                node = *(void **)node;
                if (node == 0)
                    break;
            } while (*(s32 *)((u8 *)*(void **)((u8 *)node + 4) + 4) != searchKey);
            entry = node;
        }
    }

    if (isIdInRange(taggedId)) {
        taggedId |= 0x40000000;
    } else {
        taggedId |= 0x80000000;
    }

    if (entry != 0) {
        listPushBack((u8 *)entry + 4, taggedId);
    } else {
        entry = allocPoolCell(taggedId);
        listPushFront(&entry, (void *)searchKey);
        listPushFront(D_020223E0, entry);
    }
}
