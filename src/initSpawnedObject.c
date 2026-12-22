extern s32 findKindIndex(s16);
extern void sub_080C31E0(void *, void *);

/* Global state: sprite flags word ORed into new objects. */
struct GameGlobals { u8 _0[0x18C2]; u16 objFlags; };
extern struct GameGlobals gMainWorkspace;

/* 20-byte per-object definition record; +2 is a per-object type/param word. */
struct ObjDefRecord { u8 _0[2]; s16 kind; u8 _rest[16]; };
extern struct ObjDefRecord gSpriteKindTable[];

/* Initialize a spawned object from its definition: set its id and per-id
 * record, copy its spawn coordinates (definition +4 points at an s16 x/y
 * pair) as 16.16, zero its motion/timer fields, register its active slot and
 * hand the global sprite flags back to the caller; if no slot is free,
 * switch the owner's script state instead. */
/**
 * Initialize a spawned object from its definition record: store its kind index and per-kind data, copy
 * the spawn coordinates as 16.16 fixed point, clear its motion and timer fields, register it in the
 * active-slot table and return the global sprite flags. If no slot is free it hands the owner back to
 * its default handler instead.
 */
void initSpawnedObject(void *owner, u16 *outFlags, u8 *spawnedObj, void *defRecord, s32 defIndex) {
    u16 kindIndex;
    s32 zero;
    struct ObjDefRecord *kindTable;
    s16 *spawnCoords;
    s32 activeSlot;

    kindIndex = (u16)defIndex;
    zero = 0;
    *(u16 *)(spawnedObj + 0x1C) = kindIndex;
    kindTable = gSpriteKindTable;
    *(s32 *)(spawnedObj + 0x18) = kindTable[(s16)kindIndex].kind;
    spawnCoords = *(s16 **)((u8 *)defRecord + 4);
    *(s32 *)(spawnedObj + 8) = (s32)spawnCoords[0] << 16;
    *(s32 *)(spawnedObj + 0xC) = (s32)spawnCoords[1] << 16;
    *(s32 *)(spawnedObj + 0x10) = zero;
    *(s32 *)(spawnedObj + 0x14) = zero;
    *(s32 *)(spawnedObj + 0x2C) = zero;
    *(u16 *)(spawnedObj + 4) = zero;
    activeSlot = findKindIndex(*(s16 *)(spawnedObj + 0x1C));
    *(u16 *)(spawnedObj + 0x22) = activeSlot;
    if ((s32)((u16)activeSlot << 16) < 0) {
        sub_080C31E0(owner, *(void **)((u8 *)owner + 0x24));
        return;
    }
    *outFlags = gMainWorkspace.objFlags;
}
