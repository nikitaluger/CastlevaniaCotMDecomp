extern void *sub_0800355C(void);
extern void sub_0800168C(void *, s32, s32, s32);
extern void setDisplayEngineMode(s32);
extern void sub_080114DC(void *, s32, s32, s32);
extern void sub_08014288(void *, void *, void *);
extern void *sub_08016190(void);
extern void sub_08016664(void *, s32);
extern void sub_08097D18(void *, void *, void *, s32, s32);
extern void sub_08097EB4(s32);
extern void sub_080B05EC(void *, s32, s32, s32);
extern s32 sub_080B0614(void *, s32);
extern void sub_080B06CC(void *);
extern void sub_080C31E0(void *, s32);
extern void sub_080C31E4(void *, void *, s32);
extern void sub_08097D90(void);


extern u8 D_081021C4[];

typedef struct { s32 v; } Field_s32;
typedef struct { u16 v; } Field_u16;
typedef struct { u8 v; } Field_u8;
typedef struct { void * v; } Field_void;
typedef struct
{
    u16 m0;
    u8 pad2[0x2];
    u16 m4;
    u8 pad6[0xE];
} Row_D_080CB2B8;
typedef struct
{
    Row_D_080CB2B8 r[1];
} Rows_D_080CB2B8;
extern Rows_D_080CB2B8 D_080CB2B8;
typedef struct
{
    u16 m0;
    u16 m2;
    u16 m4;
    u16 m6;
} View_D_081021C4;
void sub_080AAE24(void *arg0_in) {
    u8 dead_count_0;
    u8 dead_count_1;
    u8 dead_count_2;
    u8 dead_count_3;
  void * arg0;
    s32 sp4;
    void *sp8;
    s32 temp_r8;
    void *temp_r0_2;
    void *temp_r5;
    void *r7;
    u16 idx2;
    u8 *ptr;
    s16 idx3;
    u8 *r4b;
    
    
    u8 *r9v;
    dead_count_0 = 0;
    dead_count_1 = 0;
    dead_count_2 = 0;
    dead_count_3 = 0;
  arg0 = arg0_in;
  arg0_in = 0;

    temp_r8 = *(s32 *)((u8 *)arg0 + 0xAC);

    r7 = sub_0800355C();
    if (r7 == NULL) goto fail;
    (((Field_void *) ((u8 *)arg0 + 0x38))->v) = r7;
    sub_0800168C(arg0, 0, 0x248, 0);
    if (*(void **)((u8 *)arg0 + 0x3C) == NULL) goto fail;
    (((Field_s32 *) ((u8 *)r7 + 0x1C))->v) = 2;
    temp_r5 = *(void **)((u8 *)arg0 + 0x3C);
    sp4 = (s32)((u8 *)temp_r5 + 0x34);
    r9v = (void *) ((0x48) + (s32) temp_r5);
    sub_08014288(arg0, temp_r5, (void *)sub_08097D90);
    sub_08097D18(arg0, r7, temp_r5, temp_r8, 0x64);
    sub_080B05EC(r7, (void *)sp4, 0x28, 8);
    sub_080114DC(r7, (void *)sp4, 9, 0);
    sub_08097EB4(0x083F4A9C);
    setDisplayEngineMode(0x0A);
    temp_r0_2 = sub_08016190();
    (((Field_void *) ((u8 *)temp_r5 + 0x28))->v) = temp_r0_2;
    if (temp_r0_2 == NULL) goto fail;
    goto after_fail;
fail:
    sub_080C31E0(arg0, *(s32 *)((u8 *)arg0 + 0x24));
    return;
after_fail:
    (((Field_u8 *) ((u8 *)temp_r0_2 + 1))->v) = 5;
    (((Field_u8 *) ((u8 *)(*(void **)((u8 *)temp_r5 + 0x28)) + 2))->v) = 8;
    (((Field_u16 *) ((u8 *)(*(void **)((u8 *)temp_r5 + 0x28)) + 4))->v) = (D_080CB2B8).r[(*(s16 *)((u8 *)temp_r5 + 0x1C))].m0;
    (*((u16 *) (((char *) ((u8 *)(*(void **)((u8 *)temp_r5 + 0x28)) + 6)) + 0x0))) = ((View_D_081021C4 *) D_081021C4)->m0;
    (((Field_u8 *) ((u8 *)(*(void **)((u8 *)temp_r5 + 0x28)) + 3))->v) = 1;
    (((Field_u16 *) ((u8 *)(*(void **)((u8 *)temp_r5 + 0x28)) + 8))->v) = ((View_D_081021C4 *) D_081021C4)->m2;
    (((Field_u16 *) ((u8 *)(*(void **)((u8 *)temp_r5 + 0x28)) + 0x0A))->v) = ((View_D_081021C4 *) D_081021C4)->m4;
    (((Field_u16 *) ((u8 *)(*(void **)((u8 *)temp_r5 + 0x28)) + 0x0C))->v) = ((View_D_081021C4 *) D_081021C4)->m6;
    { (((Field_u16 *) ((u8 *)(*(void **)((u8 *)temp_r5 + 0x28)) + 0x0E))->v) = (D_080CB2B8).r[(*(s16 *)((u8 *)temp_r5 + 0x1C))].m4;
    (((Field_void *) ((u8 *)(*(void **)((u8 *)temp_r5 + 0x28)) + 0x10))->v) = r7;
    (((Field_s32 *) ((u8 *)temp_r5 + 0x48))->v) = sub_080B0614(arg0, 0);
    *(s32 *)(r9v + 4) = sub_080B0614(arg0, 1);
    sub_080B06CC((u8 *)temp_r5 + 0x68);
    (((Field_u16 *) ((u8 *)temp_r5 + 4))->v) = *(u16 *)((u8 *)temp_r5 + 4) | 0x200;
    (((Field_s32 *) ((u8 *)temp_r5 + 0x240))->v) = *(s32 *)((u8 *)temp_r5 + 0x18);
    (((Field_s32 *) ((u8 *)temp_r5 + 0x244))->v) = 0;
    sub_08016664(arg0, 0);
    idx2 = *(s16 *)((u8 *)arg0 + 0x22);        dead_count_0++;
        dead_count_1++;
        do { dead_count_2++; dead_count_3++; } while (0);
    }
    r7 = (void *) *(u16 *)((u8 *)arg0 + 2); (((Field_u16 *) ((u8 *)arg0 + 2))->v) = (u32) r7 | 0x1000;
    ptr = (void *) ((idx2 * 2) + (s32) arg0);
    ptr[0x19] = 0;
    sp8 = ((void *) ((0x18) + (s32) arg0));
    sub_080C31E4(sp8, (u8 *)((void *) ((0x18) + (s32) arg0)) + 0x0A, *(s32 *)0x08671BB0);
    ((u8 *)((void *)((u8 *)arg0 + *(s16 *)((u8 *)arg0 + 0x22) * 2)))[0x19] = ((u8 *)((void *)((u8 *)arg0 + *(s16 *)((u8 *)arg0 + 0x22) * 2)))[0x19] + 1;
    idx3 = *(s16 *)((u8 *)arg0 + 0x22);
    r4b = (void *) ((idx3 * 2) + (s32) sp8);
    dead_count_3 = *r4b;
    sub_080C31E0(arg0, (*(s32 *)((u8 *)(*(void **)((u8 *)arg0 + 0x14)) + dead_count_3 * 4)));
}
