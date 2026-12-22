extern void invokeScriptStep(void *, void *, s32);
extern void sub_080C31E8(void *, void *, s32, s32);
extern void setSpriteFacingToTarget(s32, s32);
extern void setAnimationFrame(s32, void *, s32, s32);
extern void sub_08011460(s32, void *, s32);

void sub_080B7EE4(void *arg0) {
    u8 *self = (u8*)arg0;
    if (*(u8*)(self + *(s16*)(self + 0x22) * 2 + 0x19) == 0x10) {
        s32 *lit;
        *(u8*)(self + *(s16*)(self + 0x22) * 2 + 0x17) = 0;
        lit = (s32*)0x08671BD8;
        sub_080C31E8(self + 0x18, self + 0x22, 1, *lit);
    }
}

void sub_080B7F5C(void *arg0) {
    u8 *self = (u8*)arg0;
    u8 *r5 = (u8*)*(void **)(self + 0x3C) + 0x48;
    s32 *lit;
    setSpriteFacingToTarget(*(s32*)(self + 0x38), *(s32*)((u8*)*(void **)(self + 0x3C) + 8));
    if (*(u8*)(self + *(s16*)(self + 0x22) * 2 + 0x19) == 4) {
        *(u8*)(r5 + 9) = 0;
        *(u8*)(self + *(s16*)(self + 0x22) * 2 + 0x19) = 0;
        lit = (s32*)0x08671BB0;
        invokeScriptStep(self + 0x18, self + 0x22, *lit);
    }
}

/* Run one step of the entity's command script; command 0x10 clears the current
 * command byte and reloads the script from the default command table. */
void sub_080B8150(void *arg0) {
    u8 *obj = (u8*)arg0;
    s32 *lit;
    setSpriteFacingToTarget(*(s32*)(obj + 0x38), *(s32*)((u8*)*(void **)(obj + 0x3C) + 8));
    if (*(u8*)(obj + *(s16*)(obj + 0x22) * 2 + 0x19) == 0x10) {
        *(u8*)(obj + *(s16*)(obj + 0x22) * 2 + 0x19) = 0;
        lit = (s32*)0x08671BB0;
        invokeScriptStep(obj + 0x18, obj + 0x22, *lit);
    }
}

void sub_080B8084(void *arg0) {
    u8 *self = (u8*)arg0;
    s32 v38 = *(s32*)(self + 0x38);
    u8 *p3C = *(u8 **)(self + 0x3C);
    u8 *r4 = p3C + 0x34;
    s32 *lit;
    setAnimationFrame(v38, r4, 6, 0);
    sub_08011460(v38, r4, 0x40000);
    if (*(u8*)r4 & 2) {
        *(u8*)(self + *(s16*)(self + 0x22) * 2 + 0x19) = 0;
        lit = (s32*)0x08671BB0;
        invokeScriptStep(self + 0x18, self + 0x22, *lit);
    }
}
