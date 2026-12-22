extern u8 gObjectRegistry[];
u32 sub_08016990(void)
{
    u32 *head = (u32 *)0x02020BC0;
    u32 *v2 = *head;
    u32 v3;
    if (v2 == 0) return 0;
    v3 = *(u32 *)((u8 *)v2 + 4);
    *head = v3;
    if (v3 == 0) { u32 *p = (u32 *)gObjectRegistry; *head = *(p + 1); }
    if (*head == *(u32 *)0x02020BC8) *head = 0;
    return *v2;
}
