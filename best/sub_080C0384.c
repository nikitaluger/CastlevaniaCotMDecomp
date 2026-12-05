/* machine draft (m2c) for agbcc -mthumb-interwork -O2 -fno-strength-reduce, tried by autopilot */
typedef struct {
    char pad0[0x24];
    u16 m24;
    u16 m26;
    s16 m28;
    char pad2A[0xA];
    s32 m34;
} Rec_sub_080C0384_arg0;

void sub_080C0384(void *arg0, u16 arg1) {
    u16 temp_r1;

    temp_r1 = arg1;
    if ((((Rec_sub_080C0384_arg0 *) arg0)->m34) == 0x68736D53) {
        (((Rec_sub_080C0384_arg0 *) arg0)->m26) = temp_r1;
        (((Rec_sub_080C0384_arg0 *) arg0)->m24) = temp_r1;
        (((Rec_sub_080C0384_arg0 *) arg0)->m28) = 0x100;
    }
}
