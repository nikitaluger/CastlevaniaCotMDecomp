void freeHeapBlock(s32);
void removeNodeFromList(void *, void *);
void disposeObject(s32);
void trimObjectPool(void);

extern u8 gCameraState[];
extern u32 gTimedObjectListHead;

/** One frame of the timed object list: ages every object and, when an object's
 *  timer reaches zero, removes it from the list, releases the graphics handles
 *  of its child links and trims the object pool back. */
void updateTimedObjectList(void) {
    u32 listHeadOffset;
    void **listNode;

    listHeadOffset = 0xAA;
    listHeadOffset <<= 3;  /* head of the timed object list at gCameraState + 0x550 */
    listNode = *(void ***)(gCameraState + listHeadOffset);

    while (listNode != 0) {
        void **object;
        s32 timer;
        object = (void **)listNode[1];
        timer = ((s32 *)object)[1];
        timer--;
        ((s32 *)object)[1] = timer;
        if (timer == 0) {
            void **child;
            removeNodeFromList(&gTimedObjectListHead, object);
            child = (void **)*object;
            while (child != 0) {
                s32 flags;
                s32 handle;
                flags = ((s32 *)child)[1];
                handle = flags & 0x0FFFFFFF;
                if (flags < 0) {
                    freeHeapBlock(handle);
                } else if (flags & 0x40000000) {
                    disposeObject(handle);
                }
                ((s32 *)child)[1] = 0;
                child = (void **)*child;
            }
        }
        listNode = (void **)*listNode;
    }
    trimObjectPool();
}
