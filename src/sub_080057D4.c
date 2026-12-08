typedef struct {
    u8 pad[10];
    u8 fA;
} MainWorkspace;

void sub_080057D4(void)
{
    u32 *p;
    u32 v;

    if (((MainWorkspace *)0x02025FF0)->fA != 0) {
        return;
    }
    p = (u32 *)0x0200A260;
    v = *p + 1;
    *p = v;
    if (v == 0) {
        *p = 1;
    }
}
