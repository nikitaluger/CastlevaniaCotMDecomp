extern u8 D_00000009[];
extern s32 D_08106DCC[];

void sub_080060C4(s32 arg0, s32 arg1, s32 arg2, void (*arg3)()) {
    u32 i;
    s32 *entry;
    u32 count;
    u16 n;
    i = 0;
    n = (u32)D_00000009;
    if (i < n) {
        count = n;
        entry = D_08106DCC;
        do {
            s32 temp = *entry;
            if (temp != 0) {
                if (arg0 != 0) {
                    arg3(temp, arg1, arg2);
                } else {
                    arg3(temp, arg1);
                }
            }
            entry += 3;
            i++;
        } while (i < count);
    }
}
