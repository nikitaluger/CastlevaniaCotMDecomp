extern u8 gMainWorkspace[];
u32 sub_0808D2E4(u32 arg0)
{
    u8 *base = gMainWorkspace;
    return *(u32 *)(base + 0x18B8) & arg0;
}
