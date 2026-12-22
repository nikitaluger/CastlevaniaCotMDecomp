extern void *gSramSaveBase;        /* pointer to the loaded record block */
extern u8 D_02025358[];         /* 0x10-byte header template */
void callCopiedRoutine(void *dst, void *src, s32 size);

/* Copy the 0x10-byte header template into the block pointed to by
 * gSramSaveBase. */
void sub_08010250(void) {
    callCopiedRoutine(gSramSaveBase, D_02025358, 0x10);
}
