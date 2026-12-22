void *allocPoolNode(void);

struct Node { u32 p0; s16 p4; s16 p6; };

extern u8 gPoolNodeBase[];

/**
 * Registers a size/payload pair in the fixed pool: allocates a node, files it in the size class taken
 * from the pool header, keeps each bin's list sorted by size, and returns the payload it displaced
 * from an equal-sized entry (0 if inserted, -1 if no node is free).
 */
s32 allocPoolEntry(s32 size, void *payload) {
    u8 *poolBase = gPoolNodeBase;
    struct Node *nodes = (struct Node *)poolBase;
    u8 *poolHeader;
    u8 *binTable;
    s32 oldPayload = 0;
    struct Node *new;
    struct Node *entry;
    struct Node *prevEntry;
    s32 entrySize;
    int binOffset;

    new = allocPoolNode();
    if (new == 0) return -1;
    new->p4 = size;
    new->p0 = (u32)payload;
    poolHeader = poolBase;
    poolHeader -= 0x18;
    *(u32 *)poolHeader |= 0x40000000;
    binOffset = *(u16 *)(poolHeader + 0xC) * 4;
    binTable = poolBase + 0x100;
    entry = *(struct Node **)(binTable + binOffset);
    if (entry != 0) {
        entrySize = entry->p4;
        if (size <= entrySize) {
            if (size == entrySize) goto block_15;
            new->p6 = ((s32)entry - (s32)nodes) >> 3;
            *(struct Node **)(binTable + *(u16 *)(poolHeader + 0xC) * 4) = new;
            return 0;
        }
        prevEntry = entry;
        if (entry->p6 != -1) {
            if (entrySize <= size) {
                while (1) {
                    prevEntry = entry;
                    entry = (struct Node *)((u8 *)nodes + prevEntry->p6 * 8);
                    if (entry->p6 != -1) {
                        if (entry->p4 > size) goto block_11;
                    } else {
                        break;
                    }
                }
            } else {
block_11:
                if (entry->p6 != -1) entry = prevEntry;
            }
        }
        if (entry->p4 != size) {
            new->p6 = entry->p6;
            entry->p6 = ((s32)new - (s32)nodes) >> 3;
            {
return oldPayload;
}
        }
block_15:
        new->p0 = 0;
        oldPayload = entry->p0;
        entry->p0 = (u32)payload;
    } else {
        new->p6 = 0xFFFF;
        *(struct Node **)(binTable + *(u16 *)(poolHeader + 0xC) * 4) = new;
    }

    return oldPayload;
}
