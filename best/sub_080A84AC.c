void copyPoseAttrs(void *, void *);

void sub_080A84AC(void *arg0, void *arg1, void *arg2, void *arg3)
{
    u32 idx3;
    s32 poseIndex;
    u16 val;
    u8 *a2;
    u8 *a3;
    u32 *dirTable;
    s32 dirIndex;
    u8 *dirEntryAddr;

    a2 = (u8 *)arg2;
    a3 = (u8 *)arg3;
    poseIndex = 0;

    idx3 = (u32)((*(u16 *)((u8 *)arg0 + 8) + 0x1000) & 0xFFFF) >> 13;

    dirTable = **(u32 ***)((u8 *)arg1 + 8);
    dirIndex = *(s16 *)((u8 *)arg1 + 0x0E) + *(u8 *)((u8 *)arg1 + 1);
    dirEntryAddr = (u8 *)((u32)dirIndex * 4 + (u32)dirTable) - 4;
    val = *(u16 *)(dirEntryAddr + 2);

    switch (val) {
    case 0:
        poseIndex = 0;
        break;
    case 3:
        poseIndex = 1;
        break;
    case 6:
        poseIndex = 2;
        break;
    case 13:
        poseIndex = 3;
        break;
    case 16:
        poseIndex = 4;
        break;
    case 18:
        poseIndex = 5;
        break;
    default:
        break;
    }

    copyPoseAttrs(*(void **)(a2 + 0x28), (u8 *)0x08101D1C + idx3 * 16 + (u32)poseIndex * 128);
    copyPoseAttrs(*(void **)(a3 + 0x114), (u8 *)0x08101D1C + idx3 * 16 + (u32)poseIndex * 128 + 8);
}
