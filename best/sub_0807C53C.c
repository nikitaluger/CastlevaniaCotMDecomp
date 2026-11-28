s32 applyAreaEffectBehavior(void *, s32, void *);

void sub_0807C53C(void *self) {
    u8 *s = (u8 *)self;
    u8 *comp = *(u8 **)(s + 0x6C);
    u8 *ctx = comp + 4;
    s32 stateObj = *(s32 *)(s + 0x38);
    s32 action = applyAreaEffectBehavior(self, stateObj, ctx);
    if (action == 0) return;
}
