extern void updateTimedObjectList(void);
extern void updateObjectTree(void *root);
extern void sub_08003AC8(void);
extern void updateVirtualInputFromRaw(void);
extern void sub_08002FD4(void);

/* Node of the object tree: id at +0, parent at +0x28, next sibling at +0x2C,
 * first child at +0x30. */
struct ObjNode;

/* The main-object manager. +0x4C holds the root of the object tree that
 * updateObjectTree walks. */
struct MainObj {
    u8 pad[0x4C];
    struct ObjNode *root;
};

/* One frame of the object system: retire expired timed objects, walk the tree
 * rooted at mainObj->root and update every live object, refresh the affine/input
 * state, then project entities to screen space and build the display lists. */
void sub_08002C74(struct MainObj *mainObj) {
    updateTimedObjectList();
    updateObjectTree(mainObj->root);
    sub_08003AC8();
    updateVirtualInputFromRaw();
    sub_08002FD4();
}
