extern s32 sub_08014938(s32);
extern s32 sub_08014900(s32);
extern void sub_080114DC(s32, void *, s32, s32);
extern void sub_080C31E4(void *, void *, s32);
extern void sub_080C31E0(s32, s32);

void sub_080B3CE0(u8 *self) {
    void *script = *(void **)(self + 0x38);
    u8 *state = *(u8 **)(self + 0x3c);
    u8 *anim = state + 0x34;
    u8 *body = state + 0x48;
    s32 v;

    *(u8 *)(body + 0x1e) = 0;
    v = sub_08014938(*(s32 *)(state + 8));
    if (*(u16 *)(state + 2) & 0x10) {
        if (v != 1) goto tail;
    } else {
        if (v != -1) goto tail;
        if (*(u8 *)(body + 0x20) != 1) goto tail;
    }
    if (sub_08014900(*(s32 *)(state + 8)) <= 0x70000000) goto tail;
    if (*(s32 *)(state + 0x10) == 0) goto tail;
    *(s32 *)(state + 0x14) = 0xFFFF0000;
    sub_080114DC((s32)script, anim, 0x25, 0);
    *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
    goto tail2;
tail:
    *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
tail2:
    sub_080C31E0((s32)self, *(s32 *)((u32)((u8)*(self + 0x18 + *(s16 *)(self + 0x22) * 2) * 4) + *(u32 *)(self + 0x14)));
}
