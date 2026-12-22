extern s32 sub_080C3B80(s32);
extern u32 sub_080C413C(u32);
void sub_080C3D58(u8 *obj)
{
    s32 sl;
    s32 fldE;
    u32 v2;
    u32 v3;
    u32 flags;
    u32 b2a;
    u32 mode;
    u32 t;
    s32 trigA;
    s32 trigB;
    s32 sinC;
    s32 cosC;
    u8 *node;
    u32 savedB4;
    u32 v11;
    u32 v12;
    u32 v13;
    s32 v14;
    s32 v15;
    s32 v17;
    s32 v18;
    u32 v20;
    s32 v21;
    s32 v22;
    s32 v23;
    s32 v24;
    s32 v25;
    s32 v26;
    u32 idx;
    
    
    do {
    sl = *(s16 *)(obj + 0xC);
    fldE = *(s16 *)(obj + 0xE);
    v2 = *(u16 *)(obj + 0x10);
    v3 = *(u16 *)(obj + 2);
    flags = (v3 & 0x30) ^ ((v3 & 0xC0) >> 2);
    b2a = *(u8 *)(obj + 0x2A);
    } while (0);
    if ((b2a & 0x10) != 0) {
        mode = v3 & 0x300;
    } else if (v2 == 0) {
               if (sl == 0x100 && fldE == sl) {
        mode = 0;
        goto loopPrep;
    } else {
        if (v2 != 0 || (u32)(sl + 0xFF) <= 0x1FE) mode = 0x300;
        else if ((u32)(fldE + 0xFF) > 0x1FE) mode = 0x100;
        else mode = 0x300;
    }
           } else {
        mode = 0x300;
    }
    v17 = mode;
    v18 = v17;
    if (v18 == 0) goto loopPrep;
    if (*(u32 *)0x03000C80 <= 0x1F && sl != 0 && fldE != 0) {
        if (sl >= 0) {
            if ((flags & 0x10) != 0) {
            sl = -sl;
            v2 = -v2;
        }
        } else {
            if ((flags & 0x10) == 0) v2 = -v2; else sl = -sl;
        }
        if (fldE < 0) {
            if ((flags & 0x20) == 0) v2 = -v2; else fldE = -fldE;
        } else if ((flags & 0x20) != 0) {
            fldE = -fldE;
            v2 = -v2;
        }
        trigA = sub_080C3B80(sl);
        trigB = sub_080C3B80(fldE);
        t = sub_080C413C(v2);
        if ((s32)t < 0) t += 0xFF;
        sinC = (s32)t >> 8;
        t = sub_080C413C(v2 + 0x4000);
        if ((s32)t < 0) t += 0xFF;
        cosC = (s32)t >> 8;
    } else {
        goto epilogue;
    }
loopPrep:
    node = (u8 *)(*(u32 *)(obj + 0x24) + ((u32)*(u16 *)(obj + 0x28) << 3));
    savedB4 = *(u32 *)0x030026B4;
    loop_goto_1:
    if (1)
    {
        s32 v18_a1;
        s32 v17_a1;
        u32 dst_arm;
        v11 = *(u16 *)(node + 6);
        v12 = (v11 & 0xE000) | (*(u16 *)(obj + 2) & 0x1C00) | mode | ((v11 & 0xF0) << 24);
        if ((v11 & 4) == 0) v13 = ((*(u16 *)obj & 0xFC00) + *(u16 *)(node + 4));
        else v13 = (*(u16 *)(node + 4)) + (*(u16 *)obj);
        v13 = (v13 << 16) >> 16;/*__repair_loop_weight*/do {do {{
        v14 = *(s16 *)node;}} while (0);} while (0);
        v15 = *(s16 *)(node + 2);
        if (mode == 0) {
            v20 = v12 ^ (flags << 24);
            {
                u32 __repair_shifted_1;
                b2a = v20 & 0xC000;
                __repair_shifted_1 = v20 & 0xC0000000;
                b2a >>= 12;
                __repair_shifted_1 >>= 30;
                idx = ((b2a) + (__repair_shifted_1)) << 2;
            }
            v17_a1 = *(s32 *)(idx + 0x080C4260);
            v18_a1 = *(s32 *)(idx + 0x080C4230);
            if ((flags & 0x10) != 0) v14 = -v14 - (v18_a1 << 1);
            if ((flags & 0x20) != 0) v15 = -v15 - (v17_a1 << 1);
        } else {
            if ((mode & 0x200) != 0) {

                b2a = (((v12 & 0xC000) >> 12) + ((v12 & 0xC0000000) >> 30)); idx = b2a << 2;
                v17_a1 = (*(s32 *)(idx + 0x080C4260)) << 1;
                v18_a1 = (*(s32 *)(idx + 0x080C4230)) << 1;
                v14 -= v18_a1 >> 1;
                v15 -= v17_a1 >> 1;
            } else {
u32 __repair_branch_idx_0;

                __repair_branch_idx_0 = (((v12 & 0xC000) >> 12) + ((v12 & 0xC0000000) >> 30)) << 2;
                v17_a1 = *(s32 *)(__repair_branch_idx_0 + 0x080C4260);
                v18_a1 = *(s32 *)(__repair_branch_idx_0 + 0x080C4230);
            }
            v20 = (v12 & 0xC000FFFF) | (*(u32 *)0x03000C80 << 25);
            v21 = trigA * (v14 + v18_a1);
            if (v21 < 0) v21 += 0xFF;
            v22 = v21 >> 8;
            v23 = trigB * (v15 + v17_a1);
            if (v23 < 0) v23 += 0xFF;
            v24 = v23 >> 8;
            v25 = cosC * v22 + sinC * v24;
            if (v25 < 0) v25 += 0xFF;
            v14 = (v25 >> 8) - v18_a1;
            v26 = sinC * (0 - v22) + cosC * v24;
            if (v26 < 0) v26 += 0xFF;
            v15 = (v26 >> 8) - v17_a1;
        }
        v14 += *(s16 *)(obj + 0x20);
        v15 += *(s16 *)(obj + 0x22);
        if ((v14 + (v18_a1 << 1) > 0) && (v14 <= 0xEF) && (v15 + (v17_a1 << 1) > 0))
    {
      dst_arm = (*(u32 *)0x030026B4 << 3) + 0x03002930;
      if (v15 <= 0x9F)
      {
            *(u32 *)dst_arm = v20 | ((v15 & 0xFF) | ((v14 & 0x1FF) << 16));
            *(u16 *)(dst_arm + 4) = v13;
            b2a = *(u32 *)0x030026B4; dst_arm = b2a + 1;
            *(u32 *)0x030026B4 = dst_arm;
            if (dst_arm > 0x7F) goto loop_goto_end_1;
              }
    }
        if ((v11 & 1) != 0) goto loop_goto_end_1;
        node += 8;
        goto loop_goto_1;
    }
    loop_goto_end_1:;
    if (mode != 0 && savedB4 != *(u32 *)0x030026B4) {
        savedB4 = (*(u32 *)0x03000C80 << 3) + 0x03002D30;
        *(u16 *)savedB4 = sl;
        *(u16 *)(savedB4 + 2) = fldE;
        *(u16 *)(savedB4 + 4) = v2;
        *(u32 *)0x03000C80 = *(u32 *)0x03000C80 + 1;
    }
epilogue:
    ;
}
