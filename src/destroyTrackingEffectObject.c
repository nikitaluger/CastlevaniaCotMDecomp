extern void freeMotionTracker(void);
extern void unlinkAndFreeObject(void);
extern void sub_08016678(void *);
extern void sub_080C31E0(void *, s32);

/* Actor teardown: release the optional +0x28 entry from the main object list
 * and the +0x2C and +0x48 entries from the secondary list, detach the work
 * object, then hand over to the update callback. */
void destroyTrackingEffectObject(void *arg0) {
    u8 *work = *(u8 **)((u8 *)arg0 + 0x3C);
    if (*(s32 *)(work + 0x28) != 0) {
        unlinkAndFreeObject();
    }
    if (*(s32 *)(work + 0x2C) != 0) {
        freeMotionTracker();
    }
    if (*(s32 *)(work + 0x48) != 0) {
        freeMotionTracker();
    }
    sub_08016678(arg0);
    sub_080C31E0(arg0, *(s32 *)(work + 0x24));
}
