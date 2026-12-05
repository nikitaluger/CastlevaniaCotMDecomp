extern void *allocSpriteObject(void);
extern s32 allocWorkSlot(u8 *,  s32);
extern s32 findKindIndex(s32);
extern void initSpriteGraphics(u8 *, u8 *, s32);
extern void *allocEffectPart(void);
extern void setAnimationFrame(u8 *,  u8 *);
extern s32 signOf(s32);
extern void setTwoSubObjectHitboxOffsets(u8 *, u8 *);
extern void registerScriptObject(u8 *, s32);
extern void _call_via_r1(u8 *, s32);
extern void startScriptStep(u8 *, u8 *, s32);
extern void sub_0803BAC0(void);
extern u8 gSpriteKindTable[];
extern u16 gTwoHitboxOffsetTable[];
extern u16 D_080CBDD0[];
extern u32 gScriptCmdCallbackTable;
extern u8 gMainWorkspace[];


typedef struct
{
    u32 m0;
    u32 m4;
    u8 pad8[0x38];
} Row_gCameraState;
typedef struct
{
    u8 head[0x1278];
    Row_gCameraState r[1];
} Rows_gCameraState;
extern Rows_gCameraState gCameraState;
void sub_0803B2F8(u8 *thread_in)
{

    s16 dead_count_0 = 0;
    s16 dead_count_1 = 0;
    s16 dead_count_2 = 0;
    s16 dead_count_3 = 0;
    u8 *__base_gCameraState_1;
u8 *__repair_phase___base_gCameraState_1;
    u8 *__base_gMainWorkspace;
    u8 *refHolder;
    u8 *sprite;
    u8 *work;
    u8 *gfxInit;
    
    
    u8 *extra;
    
    
    
s32 __repair_result_slot;
s32 __repair_result___repair_result_slot;
    u16 temp_copy;
    u8 *temp;

    refHolder = *(u8 **)(thread_in + 0xAC);
    { sprite = allocSpriteObject(); }
    if (sprite == 0)
        { _call_via_r1(thread_in, *(s32 *)(thread_in + 0x24)); return; }
    *(u8 **)(thread_in + 0x38) = sprite;
    allocWorkSlot(thread_in,  0);
    do { do { work = *(u8 **)(thread_in + 0x3C); } while (0); } while (0);
    if (work == 0)
        { _call_via_r1(thread_in, *(s32 *)(thread_in + 0x24)); return; }
    do { gfxInit = work + 0x34; } while (0);
    *(u32 *)(work + 0x24) = *(u32 *)(thread_in + 0x24);
    *(u32 *)(thread_in + 0x24) = (u32)sub_0803BAC0;
    *(s16 *)(work + 0x1C) = 0x63;
    temp = (void *)(gSpriteKindTable); temp = (void *)((char *)temp + (s32)(2));
    *(s32 *)(work + 0x18) = *(s16 *)(temp + 0x63 * 0x14);
    *(u32 *)(work + 8) = (u32)(*(s16 *)(*(u8 **)(refHolder + 4)) << 16);
    *(u32 *)(work + 0xC) = (u32)(*(s16 *)(*(u8 **)(refHolder + 4) + 2) << 16);
    __repair_result___repair_result_slot = findKindIndex(0x63);
    *(s16 *)(work + 0x22) = __repair_result___repair_result_slot;
    if ((__repair_result___repair_result_slot << 16) < 0)
        { _call_via_r1(thread_in, *(s32 *)(thread_in + 0x24)); return; }
    { u8 *__fence_gfxInit; do { __fence_gfxInit = gfxInit; } while (0); do { do { do { initSpriteGraphics(sprite, __fence_gfxInit, (s32)sub_0803BAC0 + 0x63 * 0xC); } while (0); } while (0);        dead_count_0++;
        dead_count_1++;
        dead_count_2++;
        dead_count_3++;
 } while (0); }
    __base_gCameraState_1 = allocEffectPart();
    *(u8 **)(work + 0x28) = __base_gCameraState_1;
    if (__base_gCameraState_1 == 0)
        { _call_via_r1(thread_in, *(s32 *)(thread_in + 0x24)); return; }
    __base_gCameraState_1[1] = 0;
    __base_gCameraState_1[2] = 8;
    do { __base_gCameraState_1[3] = 1; } while (0);
    *(u16 *)(__base_gCameraState_1 + 4) = *(u16 *)(gSpriteKindTable + 0x63 * 0x14);
    *(u16 *)(__base_gCameraState_1 + 8) = gTwoHitboxOffsetTable[1];
    *(u16 *)(__base_gCameraState_1 + 0xA) = gTwoHitboxOffsetTable[2];
    *(u16 *)(__base_gCameraState_1 + 0xC) = gTwoHitboxOffsetTable[3];
    *(u16 *)(__base_gCameraState_1 + 6) = gTwoHitboxOffsetTable[0];
    *(u16 *)(__base_gCameraState_1 + 0xE) = *(u16 *)(gSpriteKindTable + 0x63 * 0x14 + 4);
    *(u32 *)(__base_gCameraState_1 + 0x10) = (u32)sprite;
    *(u16 *)(__base_gCameraState_1 + 0x14) = 0;
    __repair_result_slot = (*(u16 *)sprite & 0xC00) |
            (((*(s16 *)(work + 0x22) << 6) + 0x200) |
             ((*(u16 *)(work + 0x22) + 8) << 12));
    *(u16 *)sprite = __repair_result_slot;
    __base_gMainWorkspace = gMainWorkspace;
    *(u16 *)sprite = __repair_result_slot | *(u16 *)(__base_gMainWorkspace + 0x18C2);
    *(u32 *)(sprite + 0x1C) = 0x8000000A;
    *(u32 *)(sprite + 0x14) = *(u32 *)(work + 8) -
        ((gCameraState.r[*(u8 *)(__base_gMainWorkspace + 0x18A8) + 1].m0 + 0x8000) & 0xFFFF0000);
    *(u32 *)(sprite + 0x18) = *(u32 *)(work + 0xC) -
        ((gCameraState.r[*(u8 *)(__base_gMainWorkspace + 0x18A8) + 1].m4 + 0xFFFF8000) & 0xFFFF0000);
    do { do { extra = work + 0x48; } while (0); } while (0);
    *(u32 *)(work + 0x48) = *(u32 *)(work + 8);
    *(u32 *)(extra + 4) = (u32)(*(u16 *)(*(u8 **)(refHolder + 4) + 6) << 16);
    __repair_phase___base_gCameraState_1 = allocEffectPart();
    *(u8 **)(extra + 8) = __repair_phase___base_gCameraState_1;
    if (__repair_phase___base_gCameraState_1 == 0)
        { _call_via_r1(thread_in, *(s32 *)(thread_in + 0x24)); return; }
    __repair_phase___base_gCameraState_1[1] = 0;
    __repair_phase___base_gCameraState_1[2] = 8;
    __repair_phase___base_gCameraState_1[3] = 1;
    *(u16 *)(__repair_phase___base_gCameraState_1 + 4) = *(u16 *)(D_080CBDD0 + 0x63 * 0x28 + 4);
    *(u16 *)(__repair_phase___base_gCameraState_1 + 6) = gTwoHitboxOffsetTable[8];
    *(u16 *)(__repair_phase___base_gCameraState_1 + 8) = gTwoHitboxOffsetTable[9];
    *(u16 *)(__repair_phase___base_gCameraState_1 + 0xA) = gTwoHitboxOffsetTable[10];
    *(u16 *)(__repair_phase___base_gCameraState_1 + 0xC) = gTwoHitboxOffsetTable[11];
    *(u16 *)(__repair_phase___base_gCameraState_1 + 0xE) = *(u16 *)(D_080CBDD0 + 0x63 * 0x28 + 6);
    *(u32 *)(__repair_phase___base_gCameraState_1 + 0x10) = (u32)sprite;
    *(u16 *)(__repair_phase___base_gCameraState_1 + 0x14) = 0;
    __base_gCameraState_1 = allocEffectPart();
    *(u8 **)(extra + 0xC) = __base_gCameraState_1;
    if (__base_gCameraState_1 == 0)
        { _call_via_r1(thread_in, *(s32 *)(thread_in + 0x24)); return; }
    { u8 *__fence___base_gCameraState_1; do { __fence___base_gCameraState_1 = __base_gCameraState_1; } while (0); __fence___base_gCameraState_1[1] = 0; }
    __base_gCameraState_1[2] = 8;
    __base_gCameraState_1[3] = 1;
    *(u16 *)(__base_gCameraState_1 + 4) = *(u16 *)(gSpriteKindTable + 0x63 * 0x14);
    *(u16 *)(__base_gCameraState_1 + 6) = (temp_copy = gTwoHitboxOffsetTable[4]);
    *(u16 *)(__base_gCameraState_1 + 8) = gTwoHitboxOffsetTable[5];
    *(u16 *)(__base_gCameraState_1 + 0xA) = gTwoHitboxOffsetTable[6];
    *(u16 *)(__base_gCameraState_1 + 0xC) = gTwoHitboxOffsetTable[7];
    *(u16 *)(__base_gCameraState_1 + 0xE) = *(u16 *)(gSpriteKindTable + 0x63 * 0x14 + 4);
    *(u32 *)(__base_gCameraState_1 + 0x10) = (u32)sprite;
    *(u16 *)(__base_gCameraState_1 + 0x14) = 0;
    do { do { do { do { do { setAnimationFrame(sprite,  gfxInit); } while (0); } while (0); } while (0); } while (0); } while (0);
    if (signOf(*(s32 *)(work + 8)) == 0)
        *(u16 *)(sprite + 2) |= 0x10;
    setTwoSubObjectHitboxOffsets(thread_in, sprite);
    registerScriptObject(thread_in, 1);
    *(u16 *)(thread_in + 2) |= 0x1000;
    *(u8 *)(thread_in + *(s16 *)(thread_in + 0x22) * 2 + 0x19) = 0;
    do { do { startScriptStep(thread_in + 0x18, thread_in + 0x22, *(s32 *)gScriptCmdCallbackTable); } while (0); } while (0);
    *(u8 *)(thread_in + *(s16 *)(thread_in + 0x22) * 2 + 0x19) += 1;
    {
        u8 *p;
        p = (thread_in + *(s16 *)(thread_in + 0x22) * 2) + 0x18;
        _call_via_r1(thread_in, *(s32 *)(*(u32 *)(thread_in + 0x14) + *p * 4));
    }
    return;
    _call_via_r1(thread_in, *(s32 *)(thread_in + 0x24));
}
