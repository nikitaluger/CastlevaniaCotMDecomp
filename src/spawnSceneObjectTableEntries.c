/* Walk an object's scene-object entry table from the current index, spawning
 * each entry's object at its offset until a terminating entry is hit;
 * propagate the object's state and frame to its two children, record the next
 * index, and return the terminator entry's first byte plus one. */
void postDisplaySprite(s32, s32, s32, s32, s32);

s32 spawnSceneObjectTableEntries(void *obj)
{
    u8 *self = (u8 *)obj;
    s32 entryIndex = *(u8 *)(self + 0x25);
    u8 *statePtr = self + 0x35;
    u8 state = *statePtr;
    s32 stateFlag;
    s32 callbackOffset;
    u8 *entry;
    u8 childState;
    u16 childFrame;

    {
        s32 invertedState = ~(s8)state;
        stateFlag = (u32)((0 - invertedState) | invertedState) >> 31;
    }

    if (*(u8 **)(self + 0x14) != 0)
        (*(u8 **)(self + 0x14))[0x54] = state; /* child A: state */
    {
        u8 *childB = *(u8 **)(self + 0x18);
        if (childB != 0) {
            childState = *statePtr;
            *(u8 *)(childB + 0x54) = childState; /* child B: state */
        }
    }

    entryIndex -= 1;
    callbackOffset = stateFlag << 2;
    {
        u8 *nextIndexPtr = self + 0x26;
        do {
            u8 *callbackSlot;
            entryIndex += 1;
            entry = (u8 *)*(void **)(self + 0x20) + entryIndex * 0x10;
            callbackSlot = entry + 4;
            /* Spawn the entry's object: active flag, callback, x, y, size. */
            postDisplaySprite(1, *(s32 *)(callbackSlot + callbackOffset),
                         *(s32 *)(self + 0x0C) + ((u32)entry[1] << 5),
                         (u32)*(u16 *)(entry + 2) << 5, 0x10);
            {
                u8 *childA = *(u8 **)(self + 0x14);
                if (childA != 0) {
                    childFrame = *(u16 *)(entry + 0x0C);
                    *(u16 *)(childA + 0x4C) = childFrame; /* child A: frame */
                }
            }
            {
                u8 *childB = *(u8 **)(self + 0x18);
                if (childB != 0) {
                    childFrame = *(u16 *)(entry + 0x0E);
                    *(u16 *)(childB + 0x4C) = childFrame; /* child B: frame */
                }
            }
        } while (*entry == 0);
        entryIndex += 1;
        *nextIndexPtr = entryIndex;
    }
    return *entry + 1;
}
