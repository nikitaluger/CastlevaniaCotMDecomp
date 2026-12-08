extern u8 gMainWorkspace[];
extern u8 gCameraState[];

struct D160Ws {
    u8 pad[0x24];
    void *owner;
    u16 pad2;
    u16 flags;
};

struct D160Cam {
    u8 pad[0x146E];
    u16 flags;
};

void sub_0806D160(s32 *arg0)
{
    if ((((struct D160Ws *)gMainWorkspace)->owner
            ? ((struct D160Ws *)gMainWorkspace)->flags
            : ((struct D160Cam *)gCameraState)->flags) & 0x10) {
        *arg0 += 0x40000;
    }
    if ((((struct D160Ws *)gMainWorkspace)->owner
            ? ((struct D160Ws *)gMainWorkspace)->flags
            : ((struct D160Cam *)gCameraState)->flags) & 0x20) {
        *arg0 += 0xFFFC0000;
    }
    if ((((struct D160Ws *)gMainWorkspace)->owner
            ? ((struct D160Ws *)gMainWorkspace)->flags
            : ((struct D160Cam *)gCameraState)->flags) & 0x40) {
        arg0[1] += 0xFFFC0000;
    }
    if ((((struct D160Ws *)gMainWorkspace)->owner
            ? ((struct D160Ws *)gMainWorkspace)->flags
            : ((struct D160Cam *)gCameraState)->flags) & 0x80) {
        arg0[1] += 0x40000;
    }
    arg0[2] = 0;
    arg0[3] = 0;
}
