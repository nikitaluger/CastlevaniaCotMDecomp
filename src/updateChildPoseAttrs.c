extern void copyPoseAttrs(void *, void *);
extern u8 D_080CEE58[];

/* Maps the owner's state at +0x28 to a parameter-table index, stamps that
 * index into two target objects and copies their parameter records to them. */
/* Map the owner's state to a pose-attribute table index, stamp that index into two child objects, and copy their pose attributes from the table. */ void updateChildPoseAttrs(u8 *owner, void **children) {
    s32 poseIndex = 1;
    volatile u8 indexBytes[2];
    volatile u8 *p = indexBytes;
    *p = poseIndex;
    *(p + 1) = poseIndex;

    switch (*(u16 *)(owner + 0x28)) {
    case 0x3E: poseIndex = 2; break;
    case 0x40: poseIndex = 3; break;
    case 0x42: poseIndex = 4; break;
    case 0x44: poseIndex = 5; break;
    case 0x47: poseIndex = 6; break;
    case 0x4A: poseIndex = 7; break;
    case 0x4E: poseIndex = 8; break;
    case 0x52: poseIndex = 9; break;
    case 0x53: poseIndex = 10; break;
    default: break;
    }
    *(u8 *)((u8 *)children[0] + 1) = indexBytes[0];
    *(u8 *)((u8 *)children[1] + 1) = indexBytes[1];
    copyPoseAttrs(children[0], D_080CEE58 + poseIndex * 0x10);
    copyPoseAttrs(children[1], D_080CEE58 + 8 + poseIndex * 0x10);
}
