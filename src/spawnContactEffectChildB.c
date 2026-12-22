void *allocMotionTracker(void);

struct Sub_08013F28 {
    u16 flags;
    u8 _pad[0x16];
    void *linkedObject;
    u8 _pad2[2];
    u16 timer;
    u8 _pad3[0xC];
    void * volatile effect;
};

/* Allocate a 0x14-byte effect object from the pool and initialize it with the
 * four parameters plus a back-pointer to parent; record it on the parent with
 * a 0x12C countdown, or clear the parent's flags and fail if the pool is full. */
/**
 * Allocates and initializes a contact-effect motion tracker from the pool: links the parent, copies
 * the four u16 parameters into the effect object, starts a 0x12C countdown on the parent, and returns
 * success or failure when the pool is full (clears a different parent flag bit than
 * spawnContactEffectChildA on failure).
 */
s32 spawnContactEffectChildB(void *parent, u16 param1, u16 param2, u16 param3, u16 param4)
{
    struct Sub_08013F28 *sub = *(struct Sub_08013F28 **)((u8 *)parent + 0x3C);
    if (sub->effect == NULL) {
        void *eff = allocMotionTracker();
        sub->effect = eff;
        if (eff == NULL) {
            sub->flags = (sub->flags & 0xFFF7) | 1;
            sub->linkedObject = NULL;
            return 0;
        }
    }
    {
        u8 *effectBytes = (u8 *)sub->effect;
        u16 zero = 0;
        effectBytes[1] = 1;
        *(u16 *)((u8 *)sub->effect + 2) = zero;
    }
    *(u16 *)((u8 *)sub->effect + 4) = param1;
    *(u16 *)((u8 *)sub->effect + 6) = param2;
    *(u16 *)((u8 *)sub->effect + 8) = param3;
    *(u16 *)((u8 *)sub->effect + 0xA) = param4;
    *(void **)((u8 *)sub->effect + 0xC) = parent;
    sub->timer = 0x12C;
    return 1;
}
