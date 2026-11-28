s32 applyAreaEffectBehavior(void *, s32, void *);

void sub_0807F758(void *entity) {
    u8 *e = (u8 *)entity;
    u8 *comp = *(u8 **)(e + 0x6C);
    u8 *ctx = comp + 4;
    s32 stateObj = *(s32 *)(e + 0x38);
    s32 action = applyAreaEffectBehavior(entity, stateObj, ctx);
    if (action == 0) return;
}
