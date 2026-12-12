extern u32 D_02025B7C;
extern u32 D_02025B78;
extern u32 D_02025B74;
u32 sub_080C4190(void)
{
    u32 v1 = D_02025B7C;
    u32 v2 = D_02025B78;
    if (v1 < v2) {
        u32 end = v2;
        do {
            s32 c = *(s16 *)v1;
            if (c == 0) {
                if (D_02025B74 <= v1) D_02025B74 = v1 + 0xBC;
                return v1;
            }
            v1 += 0xBC;
        } while (v1 < end);
    }
    return 0;
}
