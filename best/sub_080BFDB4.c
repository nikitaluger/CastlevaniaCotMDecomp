extern void sub_080BFDBE(unsigned char *);

void sub_080BFDB4(unsigned char *arg0)
{
    if (0x68736D53 == *(unsigned int *)(arg0 + 0x34))
        sub_080BFDBE(arg0);
}
