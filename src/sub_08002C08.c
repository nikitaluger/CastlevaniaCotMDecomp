extern void sub_08000F50(void);
extern void sub_08002B80(s16);
extern void sub_080C31E0(void *obj, s32 handler);
extern u32 D_02021E90;

void sub_08002C08(void *self) {
    if (*(u16 *)(self + 2) & 0x8000) {
        u32 t = *(u16 *)(self + 4);
        if (t != 0) {
            t--;
            *(u16 *)(self + 4) = t;
            if ((u16)t == 0) {
                sub_08000F50();
                D_02021E90 &= 0x3FFFFFFF;
            }
            return;
        }
        sub_08002B80(*(s16 *)(self + 0x38));
    }
    *(u16 *)(self + 0x22) += 1;
    sub_080C31E0(self, *(void **)(self + 0x14));
}
