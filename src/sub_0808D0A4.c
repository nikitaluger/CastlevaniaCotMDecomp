extern u8 gMainWorkspace[];

struct Workspace {
    u8 pad[0x14D8];
    u16 field0;
    u16 field1;
};

void sub_0808D0A4(s32 arg0)
{
    switch (arg0) {
    case 0:
        ((struct Workspace *)gMainWorkspace)->field0 = 0;
        ((struct Workspace *)gMainWorkspace)->field1 = 0;
        break;
    case 1:
    case 3:
        ((struct Workspace *)gMainWorkspace)->field0 = 0xFFF9;
        ((struct Workspace *)gMainWorkspace)->field1 = 7;
        break;
    case 5:
    case 6:
        ((struct Workspace *)gMainWorkspace)->field0 = 0xFFF9;
        ((struct Workspace *)gMainWorkspace)->field1 = 13;
        break;
    case 2:
    case 8:
        ((struct Workspace *)gMainWorkspace)->field0 = 0xFFF7;
        break;
    case 9:
        ((struct Workspace *)gMainWorkspace)->field0 = 0xFFF5;
        break;
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 18:
    case 19:
    case 20:
        ((struct Workspace *)gMainWorkspace)->field0 = 0xFFFB;
        break;
    case 17:
        ((struct Workspace *)gMainWorkspace)->field0 = 0xFFF9;
        ((struct Workspace *)gMainWorkspace)->field1 = 0x1C1;
        break;
    }
}
