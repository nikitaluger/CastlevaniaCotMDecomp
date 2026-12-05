
extern u8 D_080C98AF[];
extern u32 gScriptStepCallbacks[];
extern u8 gCameraState[];
extern struct S_03000830 { u8 pad[6]; u16 field6; } gCrossfadeGfxState;
extern void sub_080C31E0(void *, void *);
extern void sub_080C31E8(void *, void *, s32, u32);

void sub_08005D28(u8 *arg0)
{
    u8 *p;
    u8 v;

    p = arg0 + *(s16 *)(arg0 + 0x22) * 2;
    v = p[0x19];
    if (v == 0x10) {
        u8 *cam = gCameraState;
        *(u16 *)(cam + 0x1260) |= 0x2000;
        p = arg0 + *(s16 *)(arg0 + 0x22) * 2;
        p[0x19] = 0;
        sub_080C31E8(arg0 + 0x18, arg0 + 0x22, 6, gScriptStepCallbacks[0]);
        p = arg0 + *(s16 *)(arg0 + 0x22) * 2;
        p[0x19]++;
        {
            u8 idx;
            u8 *r4 = arg0 + 0x18;
            idx = *(r4 + *(s16 *)(arg0 + 0x22) * 2);
            sub_080C31E0(arg0, ((void **)(*(u32 *)(arg0 + 0x14)))[idx]);
        }
    } else {
        struct S_03000830 *gfx = &gCrossfadeGfxState;
        u8 val = D_080C98AF[v - 1];
        gfx->field6 = (val << 8) | (0x10 - val);
    }
}
