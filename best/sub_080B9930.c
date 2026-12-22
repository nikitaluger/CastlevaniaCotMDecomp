extern u8 *allocSpriteObject(void);
extern void allocWorkSlot(u8 *a, u32 b, u32 c, u32 d);
extern void installUpdateHandler(u8 *a);
extern void initSpawnedObject(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f);
extern void loadEffectPalette(u32 a);
extern u8 *allocEffectPart(u32 a);
extern void _call_via_r1(u8 *a, u32 b);
extern u8 *sub_08059EEC(u8 *a, u32 b);
extern void sub_080C8F50(u32 a, u32 b, u32 c);
extern u32 sub_08098744(u8 *a,  u32 b,  u32 c);
extern u32 sub_08098754(u8 *a);
extern u32 sub_08098684(u8 *a, u32 b, u32 c);
extern u32 registerScriptObject(u8 *a, u32 b);
extern void sub_080BEA24(void);
extern void sub_080BEA50(void);
extern void invokeScriptStep(u8 *a, u8 *b, u32 c);
extern u16 gSpriteKindTable[];
extern u16 D_08102E20[];
extern u8 *gCameraState;
typedef struct Rec_sub_080B9930_layer_4 {
    u8 pad0[0x4];
    u16 m4;
} Rec_sub_080B9930_layer_4;
typedef struct Rec_sub_080B9930_layer_5 {
    u8 pad0[0x6];
    u16 m6;
} Rec_sub_080B9930_layer_5;
typedef struct Rec_sub_080B9930_layer_6 {
    u8 pad0[0x8];
    u16 m8;
} Rec_sub_080B9930_layer_6;
typedef struct Rec_sub_080B9930_layer_7 {
    u8 pad0[0xA];
    u16 mA;
} Rec_sub_080B9930_layer_7;
typedef struct Rec_sub_080B9930_layer_8 {
    u8 pad0[0xC];
    u16 mC;
} Rec_sub_080B9930_layer_8;
typedef struct Rec_sub_080B9930_layer_9 {
    u8 pad0[0xE];
    u16 mE;
} Rec_sub_080B9930_layer_9;
typedef struct Rec_sub_080B9930_layer_10 {
    u8 pad0[0x10];
    u32 m10;
} Rec_sub_080B9930_layer_10;
typedef struct Rec_sub_080B9930_newobj_4 {
    u8 pad0[0x4];
    u16 m4;
} Rec_sub_080B9930_newobj_4;
typedef struct Rec_sub_080B9930_newobj_5 {
    u8 pad0[0x6];
    u16 m6;
} Rec_sub_080B9930_newobj_5;
typedef struct Rec_sub_080B9930_newobj_6 {
    u8 pad0[0x8];
    u16 m8;
} Rec_sub_080B9930_newobj_6;
typedef struct Rec_sub_080B9930_newobj_7 {
    u8 pad0[0xA];
    u16 mA;
} Rec_sub_080B9930_newobj_7;
typedef struct Rec_sub_080B9930_newobj_8 {
    u8 pad0[0xC];
    u16 mC;
} Rec_sub_080B9930_newobj_8;
typedef struct Rec_sub_080B9930_newobj_9 {
    u8 pad0[0xE];
    u16 mE;
} Rec_sub_080B9930_newobj_9;
typedef struct Rec_sub_080B9930_newobj_10 {
    u8 pad0[0x10];
    u32 m10;
} Rec_sub_080B9930_newobj_10;
typedef struct Rec_sub_080B9930_newobj_11 {
    u8 pad0[0x14];
    u32 m14;
    u8 pad18[0x44];
    u32 m5C;
} Rec_sub_080B9930_newobj_11;
typedef struct Rec_sub_080B9930_newobj_13 {
    u8 pad0[0x20];
    u32 m20;
} Rec_sub_080B9930_newobj_13;
typedef struct Rec_sub_080B9930_newobj_14 {
    u8 pad0[0x1C];
    u32 m1C;
} Rec_sub_080B9930_newobj_14;
typedef struct Rec_sub_080B9930_newobj_15 {
    u8 pad0[0x14];
    void * m14;
    u8 pad18[0xC];
    u32 m24;
} Rec_sub_080B9930_newobj_15;
typedef struct Rec_sub_080B9930_newobj_16 {
    u8 pad0[0x4C];
    u32 m4C;
} Rec_sub_080B9930_newobj_16;
typedef struct Rec_sub_080B9930_newobj_17 {
    u8 pad0[0x18];
    void * m18;
    u8 pad1C[0xC];
    u32 m28;
} Rec_sub_080B9930_newobj_17;
typedef struct Rec_sub_080B9930_newobj_18 {
    u8 pad0[0x4C];
    u32 m4C;
} Rec_sub_080B9930_newobj_18;
typedef struct Rec_sub_080B9930_newobj_19 {
    u8 pad0[0x30];
    u32 m30;
} Rec_sub_080B9930_newobj_19;
typedef struct Rec_sub_080B9930_newobj_20 {
    u8 pad0[0x34];
    u32 m34;
} Rec_sub_080B9930_newobj_20;
typedef struct Rec_sub_080B9930_r8w {
    u8 pad0[0x38];
    u32 m38;
    u32 m3C;
    u32 m40;
} Rec_sub_080B9930_r8w;
typedef struct Rec_sub_080B9930_gMainWorkspace {
    u8 pad0[0x40];
    u32 m40;
    u32 m44;
    u32 m48;
    u32 m4C;
} Rec_sub_080B9930_gMainWorkspace;
extern Rec_sub_080B9930_gMainWorkspace *gMainWorkspace;
extern u32 gScriptCallbackTable[];
extern u32 D_08670770;
extern u32 D_0600A000;

void sub_080B9930(u8 *obj)
{
    u16 *__base_gSpriteKindTable;
    Rec_sub_080B9930_gMainWorkspace *__repair_gptr0;
    u8 *obj7 = obj;
    u8 *state;
    u32 vAC;
    u8 *sl;
    Rec_sub_080B9930_r8w *r8w;
    u8 *layer;
    u8 *layer_entry;
    u8 *layer_1;
    u8 *layer_2;
    u8 *layer_3;
    Rec_sub_080B9930_layer_4 *layer_4;
    Rec_sub_080B9930_layer_5 *layer_5;
    Rec_sub_080B9930_layer_6 *layer_6;
    Rec_sub_080B9930_layer_7 *layer_7;
    Rec_sub_080B9930_layer_8 *layer_8;
    Rec_sub_080B9930_layer_9 *layer_9;
    Rec_sub_080B9930_layer_10 *layer_10;
    
    u8 *newobj_2;
    u8 *newobj_3;
    Rec_sub_080B9930_newobj_4 *newobj_4;
    Rec_sub_080B9930_newobj_5 *newobj_5;
    Rec_sub_080B9930_newobj_6 *newobj_6;
    Rec_sub_080B9930_newobj_7 *newobj_7;
    Rec_sub_080B9930_newobj_8 *newobj_8;
    Rec_sub_080B9930_newobj_9 *newobj_9;
    Rec_sub_080B9930_newobj_10 *newobj_10;
    Rec_sub_080B9930_newobj_11 *newobj_11;
    
    Rec_sub_080B9930_newobj_13 *newobj_13;
    Rec_sub_080B9930_newobj_14 *newobj_14;
    Rec_sub_080B9930_newobj_15 *newobj_15;
    Rec_sub_080B9930_newobj_16 *newobj_16;
    Rec_sub_080B9930_newobj_17 *newobj_17;
    Rec_sub_080B9930_newobj_18 *newobj_18;
    Rec_sub_080B9930_newobj_19 *newobj_19;
    Rec_sub_080B9930_newobj_20 *newobj_20;
    u8 *newobj_21;
    u16 *entry;
    u16 *src;
    u32 sp4;
    u32 idx_1;

    vAC = *(u32 *)(obj7 + 0xAC);
    sl = allocSpriteObject();
    if (sl == 0) {
        _call_via_r1(obj7, *(u32 *)(obj7 + 0x24));return;}
    *(u32 *)(obj7 + 0x38) = (u32)sl;
    allocWorkSlot(obj7, 0, 0xD8, 0);
    if (*(u32 *)(obj7 + 0x3C) == 0) { _call_via_r1(obj7, *(u32 *)(obj7 + 0x24)); return; }
    allocWorkSlot(obj7, 0, 0x38, 1);
    if (*(u32 *)(obj7 + 0x4C) == 0) {
      _call_via_r1(obj7, *(u32 *)(obj7 + 0x24));
      return;
    }
    ((u8 *)sl)[0x2A] &= 0xBF;
    state = *(u8 **)(obj7 + 0x3C);
    r8w = state + 0x48;
    sp4 = *(u32 *)(obj7 + 0x4C);
    do { do { installUpdateHandler(obj7);
    initSpawnedObject((u32)obj7, (u32)sl, (u32)state, vAC, 0x68, sp4); } while (0); } while (0);
    loadEffectPalette(0xB2B80000);
    layer_entry = allocEffectPart(0x2E20080C);
    *(u32 *)(state + 0x28) = (u32)layer_entry;
    if (layer_entry == 0)
    {
        _call_via_r1(obj7, *(u32 *)(obj7 + 0x24));
        return;
    }

    
    src = (u16 *)vAC;
    layer_1 = *(u8 **)(state + 0x28);
    layer_1[1] = 0;
    layer_2 = *(u8 **)(state + 0x28);
    layer_2[2] = 8;
    layer_3 = *(u8 **)(state + 0x28);
    layer_3[3] = 1;
    layer_4 = *(u8 **)(state + 0x28);
    __base_gSpriteKindTable = gSpriteKindTable;
    loop_goto_1:
    {
 entry = (u16 *)((u8 *)__base_gSpriteKindTable + 5 * (u32)(*(s16 *)(state + 0x1C)));
    do { do { layer_4->m4 = entry[0];
    layer_5 = *(u8 **)(state + 0x28);
    layer_5->m6 = src[0];
    layer_6 = *(u8 **)(state + 0x28);
    layer_6->m8 = src[1];
    layer_7 = *(u8 **)(state + 0x28);
    layer_7->mA = src[2];
    layer_8 = *(u8 **)(state + 0x28); } while (0); } while (0);
    layer_8->mC = src[3];
    }
    if (0)
    {
        goto loop_goto_1;
    }
    layer_9 = *(u8 **)(state + 0x28);
    layer_9->mE = entry[2];
    layer_10 = *(u8 **)(state + 0x28);
    layer_10->m10 = (u32)sl;

    layer = allocEffectPart((u32)D_08102E20);
    *(u32 *)layer_10 = (u32)layer;
    if (layer != 0)
    {
        layer[1] = 1;
        newobj_2 = *(u8 **)layer_10;
        newobj_2[2] = 8;
        newobj_3 = *(u8 **)layer_10;
        newobj_3[3] = 1;
        newobj_4 = *(u8 **)layer_10;
        newobj_4->m4 = entry[0];
        newobj_5 = *(u8 **)layer_10;
        newobj_5->m6 = D_08102E20[0];
        newobj_6 = *(u8 **)layer_10;
        newobj_6->m8 = D_08102E20[1];
        newobj_7 = *(u8 **)layer_10;
        newobj_7->mA = D_08102E20[2];
        newobj_8 = *(u8 **)layer_10;
        newobj_8->mC = D_08102E20[3];
        newobj_9 = *(u8 **)layer_10;
        newobj_9->mE = entry[2];
        newobj_10 = *(u8 **)layer_10;
        newobj_10->m10 = (u32)sl;
    }

    idx_1 = 0x1D2;
    newobj_11 = sub_08059EEC(obj7, (u32)(obj7) + idx_1);
    newobj_11->m5C = 0;
    newobj_11->m14 = (u32)newobj_11;
    sl = sub_08059EEC(obj7, (u32)(obj7) + idx_1);
    sl[0x5C] = 1;
    *(u32 *)(sl + 0x18) = (u32)sl;
    newobj_13 = sub_08059EEC(obj7, 0x1D3);
    newobj_13->m20 = (u32)newobj_13;
    sub_080C8F50(0, 0, (u32)state);
    newobj_14 = sub_08059EEC(obj7, 0x1D4);
    newobj_14->m1C = (u32)newobj_14;
    do {
sub_080C8F50(0, 0, 0);
    newobj_15 = sub_08059EEC(obj7, (u32)(obj7) + ((u32) (idx_1 - 3)));
    newobj_16 = newobj_15->m14;
    newobj_16->m4C = 0;
    newobj_15->m24 = (u32)newobj_15;
    newobj_17 = sub_08059EEC(obj7, (u32)(obj7) + ((u32) (idx_1 - 3)));
    newobj_17->m28 = (u32)newobj_17;
    newobj_18 = newobj_17->m18;
    newobj_18->m4C = (u32)*(u8 **)layer_10;
    newobj_19 = sub_08059EEC(obj7, 0x1D8);
    newobj_19->m30 = (u32)newobj_19;
    newobj_20 = sub_08059EEC(obj7, 0x1D9);
    newobj_20->m34 = (u32)newobj_20;
} while (0);
    do {
sub_080C8F50(0, 0, 0);
} while (0);
    {
sub_080C8F50(0, 0, 0);
    sub_080BEA24();
    sub_080BEA50();
    (void)D_08670770;
    (void)D_0600A000;
    sub_08098744(*(u8 **)(obj7 + 0x4C),  1,  0);
    do {
sub_08098754(*(u8 **)(obj7 + 0x4C));
} while (0);
    do {
sub_08098754(*(u8 **)(obj7 + 0x4C));
    sub_08098684(*(u8 **)(obj7 + 0x4C), 1, 1);
    r8w->m3C = 0;
    __repair_gptr0 = gMainWorkspace;
    r8w->m40 = 0x10000;
    r8w->m38 = (u32)(*(u32 *)(state + 0x18) + (u32)r8w);
__repair_gptr0->m40 = 0;
    __repair_gptr0->m44 = 0;
    __repair_gptr0->m48 = 0;
    __repair_gptr0->m4C = 0;
    newobj_21 = (u8 *)registerScriptObject(obj7, 0);
    *(u16 *)(obj7 + 2) = (*(u16 *)(obj7 + 2) | 0x1000);
    *(u8 *)(obj7 + ((u32)(s16)*(u16 *)(obj7 + 0x22) * 2) + 0x19) = 0;
    r8w->m3C = 0;
    *(u8 *)(obj7 + ((u32)(s16)*(u16 *)(obj7 + 0x22) * 2) + 0x19) += 1;
    invokeScriptStep(obj7, obj7 + 0x18, gScriptCallbackTable[0]);
    (void)gCameraState;
} while (0);
}
}
