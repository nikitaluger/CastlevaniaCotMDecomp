int sub_08061C9C(int, int);
int divideInt(int, int);

int sub_08061C3C(void)
{
    u32 i;
    u32 j;
    int n = 0;

    for (j = 0; j <= 41; j++) {
        for (i = 0; i <= 63; i++) {
            if (sub_08061C9C(i, j) != 0)
                n++;
        }
    }
    return divideInt(n * 1000, 0x3D4);
}
