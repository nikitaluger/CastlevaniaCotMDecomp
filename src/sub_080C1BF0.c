extern void unpackDouble(void *, void *);
extern void addDoubleParts(void *, void *, void *);
extern void packDouble(void);

/* Pack the two operand word-pairs into 20-byte forms, combine both forms into a
 * result, then finalize the operation. */
void sub_080C1BF0(s32 wordA0, s32 wordA1, s32 wordB0, s32 wordB1) {
    u8 packedA[0x14], packedB[0x14], result[0x14];
    volatile s32 a0 = wordA0, a1 = wordA1, b0 = wordB0, b1 = wordB1;
    unpackDouble((void *)&a0, packedA);
    unpackDouble((void *)&b0, packedB);
    addDoubleParts(packedA, packedB, result);
    packDouble();
}
