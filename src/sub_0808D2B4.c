extern u8 gMainWorkspace[];
void sub_0808D2B4(u32 arg0)
{
    u8 *base = gMainWorkspace;
    *(u32 *)(base + 0x18B8) &= ~arg0;
}
