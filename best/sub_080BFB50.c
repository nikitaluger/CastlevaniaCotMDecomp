void sub_080BFB50(u32 *p)
{
    struct S { u32 w[16]; };
    struct S z;
    *(struct S *)p = z;
}
