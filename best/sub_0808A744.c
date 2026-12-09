struct S_02025FF0 { u8 _[0x18C2]; u16 w; };
extern struct S_02025FF0 gMainWorkspace;
extern u32 gScriptCmdCallbackTable[];

s32 allocWorkSlot(u8 *, s32, s32, s32);
void *allocSpriteObject(void);
void startScriptStep(void *, void *, u32);

typedef struct Rec_sub_0808A744_gfx {
    u8 pad0[0x2];
    u16 m2;
    u16 m4;
    u16 m6;
    u16 m8;
    u8 padA[0x12];
    u32 m1C;
} Rec_sub_0808A744_gfx;
void sub_0808A744(u8 *arg0)
{
    void **cbTable;
    Rec_sub_0808A744_gfx *gfx;
    u8 *ctx;
    u8 *frameEntry;
    u32 opcode;

    if (allocWorkSlot(arg0, 0, 0x3C, 3) == 0) {
        ((void (*)(u8 *))*(u32 *)(arg0 + 0x24))(arg0);
        return;
    }
    gfx = allocSpriteObject();
    if (gfx == 0) {
        ((void (*)(u8 *))*(u32 *)(arg0 + 0x24))(arg0);
        return;
    }
    *(u32 *)(arg0 + 0x38) = (u32)gfx;
    gfx->m1C = 0x80000006;
    *(u16 *)gfx = gMainWorkspace.w;
    gfx->m4 = 0x800;
    gfx->m6 = 0x800;
    gfx->m8 = 0;
    gfx->m2 = gfx->m2 | 0x10;
    *(u8 *)(arg0 + (*(s16 *)(arg0 + 0x22)) * 2 + 0x19) = 0;
    cbTable = (void **)gScriptCmdCallbackTable;
    ctx = arg0 + 0x18;
    startScriptStep(ctx, arg0 + 0x22, *cbTable);
    *(u8 *)(arg0 + (*(s16 *)(arg0 + 0x22)) * 2 + 0x19) += 1;
    frameEntry = ctx + (*(s16 *)(arg0 + 0x22)) * 2;
    opcode = *(u8 *)frameEntry;
    ((void (*)(u8 *))(((u32 *)*(u32 *)(arg0 + 0x14))[opcode]))(arg0);
}
