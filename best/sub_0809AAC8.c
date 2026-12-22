struct S_03000830 { u8 _0[4]; u16 f4; u16 f6; };
extern struct S_03000830 gCrossfadeGfxState;
struct Target { u8 _0; u8 f1; u8 _2[8]; u16 fA; u16 fC; };
struct S_02021E90 { u8 _0[0x1278]; u32 f1278; u32 f127C; };
extern struct S_02021E90 gCameraState;
struct S_02025FF0 { u8 _0[0x18A8]; u8 f18A8; };
extern struct S_02025FF0 gMainWorkspace;
extern u32 sub_080133A4(s32, s32);
extern void *sub_0808E05C(s32, s32, int, u16);
extern void loadEffectGfxTile(u8);
extern void worldToCameraCoords(s32, s32, u16);
extern s32 _call_via_r1(s32, s32);

void sub_0809AAC8(u8 *arg0) {
    register void *sp0;
    void *sp4;
    u16 *sp8;
    s32 temp_r0_3;
    s32 lit_1;
    s32 temp_r10;
  s32 key;
    s32 var_r2_2;
    s32 var_r7;
    u32 var_r2;
    u32 var_r3;
    u32 i;
u32 __repair_phase_i;
    u32 i_1_;
    
    void **var_r1;
    void **var_r4;
    void *temp_r1;
    
    u8 *base;

    do {
    do { sp0 = *(void **)(arg0 + 0x38); } while (0);
    temp_r1 = *(void **)(arg0 + 0x3C);
    sp4 = (u8 *)temp_r1 + 0x48;
    } while (0);
    if (*(u8 *)(arg0 + 0x74) != 0) {
        gCrossfadeGfxState.f4 = 0x3F44;
        gCrossfadeGfxState.f6 = 0x60A;
    }
    *(u32 *)((u8 *)temp_r1 + 8) = *(u32 *)(arg0 + 0x4C);
    *(u32 *)((u8 *)temp_r1 + 0xC) = *(u32 *)(arg0 + 0x5C);
    {
        u8 temp_r1_2 = *(u8 *)(arg0 + 0x74);
        sp8 = (u16 *)(arg0 + 0x6C);
        if (*(s8 *)sp4 != temp_r1_2) {
            loadEffectGfxTile(temp_r1_2);
            if (*(s8 *)sp4 == 2) {
                i = 0;
                var_r1 = (void **)((u8 *)sp4 + 4);
                do { *(u8 *)((u8 *)*var_r1 + 1) = 0; var_r1++; i++; } while (i <= 0x31);
            } else if (*(u8 *)(arg0 + 0x74) == 2) {
                i = 0;
                lit_1 = 1;
                var_r1 = (void **)((u8 *)sp4 + 4);
                do { *(u8 *)((u8 *)var_r1[i] + 1) = lit_1;  i++; } while (i <= 0x31);
            }
            *(u8 *)sp4 = *(u8 *)(arg0 + 0x74);
        }
    }
    if (*(u16 *)((u8 *)sp4 + 2) != *sp8) {
        u32 r12, r7;
        s32 *cmd = (s32 *)0x08671BFC;
        var_r4 = (void **)((u8 *)sp4 + 4);
        temp_r10 = _call_via_r1(*sp8 + 0x4000, *cmd);
        (void)&temp_r0_3;
        temp_r0_3 = _call_via_r1(*sp8, *cmd);
        __repair_phase_i = 0;
        var_r3 = temp_r0_3 * 4;
        var_r2 = temp_r10 * 4;
        r12 = temp_r0_3 * 8;
        r7 = temp_r10 * 8;
        do {
            (*(struct Target **)var_r4)->fA = var_r2 >> 16;
            {
                struct Target *tmp = *(struct Target **)var_r4;
                var_r4++;
                tmp->fC = var_r3 >> 16;
            }
            var_r3 += r12;
            var_r2 += r7;
            __repair_phase_i++;
        } while (__repair_phase_i <= 0x31);
        if (((*(u8 *)(arg0 + 2 * *(s16 *)(arg0 + 0x22) + 0x19) & 3) == 0) && *(u8 *)(arg0 + 0x74) == 2) {
            i = 0;
            var_r2_2 = temp_r0_3 * 4;
            key = temp_r10;
            var_r7 = temp_r10 * 4;
            while (i <= 0x9F) {
                if (sub_080133A4(*(s32 *)((u8 *)temp_r1 + 8) + var_r7, *(s32 *)((u8 *)temp_r1 + 0xC) + var_r2_2) != 0) {
                    sub_0808E05C(*(s32 *)((u8 *)temp_r1 + 8) + var_r7, *(s32 *)((u8 *)temp_r1 + 0xC) + var_r2_2, 6, 8);
                    break;
                }
                do { var_r2_2 += temp_r0_3 * 4;
                var_r7 += key * 4;
                i++; } while (0);
            }
        }
        *(u16 *)((u8 *)sp4 + 2) = *sp8;
    }
    worldToCameraCoords(*(s32 *)((u8 *)temp_r1 + 8), *(s32 *)((u8 *)temp_r1 + 0xC), *sp8);
    base = (u8 *)&gCameraState;
    i = 0x1278;
    *(u32 *)((u8 *)sp0 + 0x14) = *(s32 *)((u8 *)temp_r1 + 8) - ((*(u32 *)(base + i + ((gMainWorkspace.f18A8 + 1) << 6)) + 0x8000) & 0xFFFF0000);
    i_1_ = 0x127C;
    *(u32 *)((u8 *)sp0 + 0x18) = *(s32 *)((u8 *)temp_r1 + 0xC) - ((*(u32 *)(base + i_1_ + ((gMainWorkspace.f18A8 + 1) << 6)) + 0xFFFF8000) & 0xFFFF0000);
}
