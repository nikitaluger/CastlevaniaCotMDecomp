extern s32 sub_08014938(s32);
extern s32 sub_08014900(s32);
extern void sub_080114DC(s32, void *, s32, s32);
extern void setSpriteFacingToTarget(s32, s32);
extern void sub_080C31E4(void *, void *, s32);
extern void sub_080C31E8(void *, void *, s32, void *);
extern s32 gMainObjTimerCallbacks;
extern s32 gScriptStepCallbacks;

struct S_02025FF0 {
    u8 pad[0x1750];
    s32 field1750;
};
extern struct S_02025FF0 gMainWorkspace;

void selectActorAttack(u8 *self) {
    void *sprite;
    u8 *state;
    u8 *anim;
    u8 *body;
    s32 v;
    s16 slot;

    sprite = *(void **)(self + 0x38);
    state = *(u8 **)(self + 0x3c);
    anim = state + 0x34;
    body = state + 0x48;

    *(u8 *)(body + 0x1e) = 0;
    v = sub_08014938(*(s32 *)(state + 8));
    if (*(u16 *)((u8 *)sprite + 2) & 0x10) {
        if (v == 1) goto body_check;
        goto fail;
    } else {
        if (v != -1) goto fail;
    }
body_check:
    if (*(u8 *)(body + 0x20) != 1) goto fail;
    if (sub_08014900(*(s32 *)(state + 8)) <= 0x700000) goto fail;
    if (*(s32 *)(state + 0x10) == 0) goto fail;
    *(s32 *)(state + 0x14) = 0xFFFA0000;
    sub_080114DC((s32)sprite, anim, 0x25, 0);
    slot = *(s16 *)(self + 0x22);
    *(u8 *)(self + slot * 2 + 0x19) = 0;
    goto call3;
fail:
    *(s32 *)(state + 0x10) = 0;
    setSpriteFacingToTarget((s32)sprite, *(s32 *)(state + 8));
    if (*(s32 *)(state + 0xc) - gMainWorkspace.field1750 <= (0xC0 << 15)) goto call4;
    *(s32 *)(state + 0x14) = 0xFFFA0000;
    sub_080114DC((s32)sprite, anim, 0x1F, 0);
    slot = *(s16 *)(self + 0x22);
    *(u8 *)(self + slot * 2 + 0x19) = 0;
call3:
    {
        s32 *hookSlot = &gMainObjTimerCallbacks;
        sub_080C31E4(self + 0x18, self + 0x22, *hookSlot);
    }
    return;
call4:
    slot = *(s16 *)(self + 0x22);
    *(u8 *)(self + slot * 2 + 0x19) = 0;
    {
        s32 *hookSlot = &gScriptStepCallbacks;
        sub_080C31E8(self + 0x18, self + 0x22, 2, (void *)*hookSlot);
    }
}
