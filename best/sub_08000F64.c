extern void *sub_08000DC4(void **list);
extern void sub_08000DD8(void **head, void *node);

extern struct { s16 value; } D_080C4214[];
extern void *D_0866C1AC[];
extern void *D_020223BC[];
extern void *D_020223B8;

void sub_08000F64(void)
{
    s32 var_r2;

    for (var_r2 = 0; var_r2 <= 1; var_r2++) {
        s16 temp_r4 = D_080C4214[var_r2].value;
        s32 var_r1;

        for (var_r1 = 0; var_r1 <= 1; var_r1++) {
            void *temp_r0;

            while ((temp_r0 = sub_08000DC4(&D_020223BC[var_r1 + var_r2 * 2])) != NULL) {
                if (*(s32 *)((u8 *)temp_r0 + 8) & 0x01000000) {
                    void *sp0 = *(void **)temp_r0;
                    **(void ***)(D_0866C1AC + temp_r4) = &sp0;
                } else {
                    **(void ***)(D_0866C1AC + temp_r4) = *(void **)temp_r0;
                }
                {
                    void *temp_r1 = D_0866C1AC[temp_r4];
                    *(s32 *)((u8 *)temp_r1 + 4) = *(s32 *)((u8 *)temp_r0 + 4);
                    *(s32 *)((u8 *)temp_r1 + 8) = *(s32 *)((u8 *)temp_r0 + 8);
                }
                sub_08000DD8(&D_020223B8, temp_r0);
            }
        }
    }
}
