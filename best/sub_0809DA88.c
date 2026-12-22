extern void playSoundPeriodically(s32, void *, s32);
extern void advanceAnimTrack(void *, void *);
extern void sub_0809E4F8(void *);
extern void advanceMotion(void *, s32);
extern void spawnRandomizedPanSound(void *, void *);
extern void markObjectRemoved(s32);
extern u32 sub_080133A4(s32, s32);
extern u32 gScriptCallbackTable;

typedef void (*callback_t)(void *, void *);

void sub_0809DA88(void *arg0) {
    
    void *body;
    void *view;
    u8 *bodyData;
    u8 *motion;
    u32 *msgPtr;
    s32 state;
    u32 i;
    s32 v;
    s32 v_1;
    s32 d;
    u32 r;
    view = *((void **)(((u8 *)arg0) + 0x38));
    body = *((void **)(((u8 *)arg0) + 0x3C));
    bodyData = ((u8 *)body) + 0x34;
    motion = ((u8 *)body) + 0x48;

    playSoundPeriodically(0x16F, ((u8 *)body) + 0x8C, 0xC);
    advanceAnimTrack(view, bodyData);
    sub_0809E4F8(arg0);
    advanceMotion(body, 0);

    state = *((u8 *)(((u8 *)arg0) + ((*(s16 *)(((u8 *)arg0) + 0x22)) * 2) + 0x19)) & 1;
    if (state == 0) {
        spawnRandomizedPanSound(arg0, body);
    }
    i = ++*((u32 *)(((u8 *)arg0) + 4));
    if (i <= 0xA0) goto tail;
    v_1 = *((s32 *)(((u8 *)body) + 0x10));
    if (v_1 > 0) {
        *((s32 *)(((u8 *)body) + 0x10)) = v_1 - 0x2000;
    } else {
        *((s32 *)(((u8 *)body) + 0x10)) = v_1 + (0x80 << 6);
    }
    if (*((s32 *)(((u8 *)body) + 0x14)) > 0) {
        *((s32 *)(((u8 *)body) + 0x14)) -= 0x2000;
    } else {
        *((s32 *)(((u8 *)body) + 0x14)) += 0x80 << 6;
    }
    v = *((s32 *)(((u8 *)body) + 0x10));
    if (v == 0) {
        markObjectRemoved(*((s32 *)(((u8 *)motion) + 0x28)));
        *((s32 *)(motion + 8)) = *((s32 *)(((u8 *)body) + 0xC));
        *((s32 *)(motion + 0x44)) = v;
        *((u8 *)(((u8 *)arg0) + ((*(s16 *)(((u8 *)arg0) + 0x22)) * 2) + 0x19)) = (u8)v;
        msgPtr = gScriptCallbackTable;
        ((callback_t)(*msgPtr))(((u8 *)arg0) + 0x18, ((u8 *)arg0) + 0x22);
    }
tail:
    d = *((s32 *)(((u8 *)body) + 0x10));
    if (d > 0) d = 0x180000; else d = -0x180000;
    r = sub_080133A4(*((s32 *)(((u8 *)body) + 8)) + d, *((s32 *)(((u8 *)body) + 0xC)));
    if (r != 0) *((s32 *)(((u8 *)body) + 0x10)) = -*((s32 *)(((u8 *)body) + 0x10));
    d = *((s32 *)(((u8 *)body) + 0x14));
    if (d > 0) d = 0x180000; else d = -0x180000;
    r = sub_080133A4(*((s32 *)(((u8 *)body) + 8)), *((s32 *)(((u8 *)body) + 8)) + d);
    if (r != 0) *((s32 *)(((u8 *)body) + 0x14)) = -*((s32 *)(((u8 *)body) + 0x14));
}
