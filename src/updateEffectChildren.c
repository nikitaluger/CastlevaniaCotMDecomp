extern void spawnEffectAtParent(void *);
extern void sub_080C31E0(void *, void *);

struct S_02025FF0 { u8 _0[0x1870]; u32 v; };
extern struct S_02025FF0 gMainWorkspace;

/* Scans both child lists (this object's and the global root's); children of a
 * specific kind have their position copied out and an effect triggered. */
/**
 * Walks this object's child list and then the global root object's child list, and for every child
 * whose type is in 0x1C6-0x1C9 it spawns that child's effect at its stored position and dispatches the
 * child's method pointer.
 */
void updateEffectChildren(void *parent) {
    void *child;

    child = *(void **)((u8 *)parent + 0x30);
    while (child != 0) {
        u16 kind = *(u16 *)child - 0x1C6;
        if (kind <= 3) {
            spawnEffectAtParent(child);
            sub_080C31E0(child, *(void **)((u8 *)child + 0x24));
        }
        child = *(void **)((u8 *)child + 0x2C);
    }

    child = *(void **)(gMainWorkspace.v + 0x30);
    while (child != 0) {
        u16 kind = *(u16 *)child - 0x1C6;
        if (kind <= 3) {
            spawnEffectAtParent(child);
            sub_080C31E0(child, *(void **)((u8 *)child + 0x24));
        }
        child = *(void **)((u8 *)child + 0x2C);
    }
}
