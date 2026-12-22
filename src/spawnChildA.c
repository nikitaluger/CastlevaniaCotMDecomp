void *allocMotionTracker(void);

struct ChildSpawnState {
    u16 flags;
    u8 _pad[0x16];
    void *child;
    u8 _pad2[2];
    u16 timer;
};

/* Lazily allocate the motion tracker of one child slot and fill it with the
 * given position and velocity: the first use allocates from the pool, and on
 * allocation failure the slot's spawn flag is cleared and the child pointer
 * reset. The tracker is marked active and its fields are written through the
 * volatile slot pointer, so every store re-reads the slot. */
s32 spawnChildA(void *self, void *volatile *subObjPtr, u16 x, u16 y, u16 speedX, u16 speedY)
{
    struct ChildSpawnState *work = *(struct ChildSpawnState **)((u8 *)self + 0x3C);
    if (*subObjPtr == NULL) {
        void *allocated = allocMotionTracker();
        *subObjPtr = allocated;
        if (allocated == NULL) {
            work->flags = (work->flags & 0xFFFB) | 1;
            work->child = NULL;
            return 0;
        }
    }
    {
        u8 *sub = (u8 *)*subObjPtr;
        u16 zero = 0;
        sub[1] = 1;
        *(u16 *)((u8 *)*subObjPtr + 2) = zero;
    }
    *(u16 *)((u8 *)*subObjPtr + 4) = x;
    *(u16 *)((u8 *)*subObjPtr + 6) = y;
    *(u16 *)((u8 *)*subObjPtr + 8) = speedX;
    *(u16 *)((u8 *)*subObjPtr + 0xA) = speedY;
    *(void **)((u8 *)*subObjPtr + 0xC) = self;
    work->timer = 0x12C;
    return 1;
}
