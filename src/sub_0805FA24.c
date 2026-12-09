extern s16 D_020279E0;
extern s16 D_020279E4;
void *createChildObject(s32, s32);
extern s32 sub_0805FBB4;
extern s32 sub_0805FBCC;

void *sub_0805FA24(s32 parent, s32 type) {
    void *obj;
    s32 *destructor;

    if ((s32)D_020279E4 <= 0) {
        if ((s32)D_020279E0 > 0) {
            obj = createChildObject(parent, type);
            if (obj != NULL) {
                D_020279E0 = (u16) D_020279E0 - 1;
                destructor = &sub_0805FBCC;
                goto installDestructor;
            }
        }
        return NULL;
    }
    obj = createChildObject(parent, type);
    if (obj != NULL) {
        D_020279E4 = (u16) D_020279E4 - 1;
        destructor = &sub_0805FBB4;
installDestructor:
        *(s32 **)((u8 *)obj + 0x24) = destructor;
        return obj;
    }
    return NULL;
}
