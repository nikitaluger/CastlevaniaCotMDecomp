extern void *sub_08016A54(void);
extern void *sub_08016AB8(void);
extern struct Registry gObjectRegistry;

struct Node {
    void *data;
    struct Node *next;
};

struct Data {
    u8 pad[2];
    u16 valueField;
    u32 lookupKey;
};

struct Registry {
    u8 pad[2];
    u16 count;
    struct Node *head;
};

/* Look up a data block by key in the global registry and update its stored
 * value. If absent, allocate a node and data pair, append it, and insert the
 * key and value. */
/**
 * Looks up the gObjectRegistry entry for a key and stores a new value in its data block, creating the
 * entry and its data block when the key is not present. Returns the data block, or NULL if allocation
 * fails.
 */
void *setRegistryEntry(void *searchKey, s32 value) {
    struct Node *entry;
    struct Node *newEntry;
    void *keyToFind;
    u16 valueToStore;

    keyToFind = searchKey;
    valueToStore = (u16)value;
    entry = gObjectRegistry.head;

    for (;;) {
        if (entry == NULL) goto alloc;
        if (((struct Data *)entry->data)->lookupKey == keyToFind) {
            ((struct Data *)entry->data)->valueField = valueToStore;
            return entry->data;
        }
        if (entry->next == NULL) break;
        entry = entry->next;
    }

alloc:
    newEntry = sub_08016AB8();
    if (newEntry == NULL) return NULL;
    newEntry->data = sub_08016A54();
    if (newEntry->data == NULL) return NULL;

    if (entry == NULL) {
        gObjectRegistry.head = newEntry;
    } else {
        entry->next = newEntry;
    }
    newEntry->next = NULL;
    gObjectRegistry.count = gObjectRegistry.count + 1;
    ((struct Data *)newEntry->data)->lookupKey = keyToFind;
    ((struct Data *)newEntry->data)->valueField = valueToStore;
    return newEntry->data;
}
