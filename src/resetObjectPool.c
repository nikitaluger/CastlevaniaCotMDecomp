/* Reset the object pool: clear the list globals and wipe all 128 0x34-byte
 * slots (0xD0 << 5 bytes) at D_0201E8A8. */
extern s32 gEntityListHead;  /* object list head */
extern s32 gHitListHead;  /* object search cursor (resume point) */
extern s32 gCurrentAttacker;  /* last object searched */
extern u8 D_0201E8A8[]; /* 128 x 0x34-byte object slots */
void sub_080008A0(void *, s32);

void resetObjectPool(void) {
    gEntityListHead = 0;
    gHitListHead = 0;
    gCurrentAttacker = 0;
    sub_080008A0(D_0201E8A8, 0xD0 << 5);
}
