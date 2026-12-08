void sub_080006C8(void)
{
    vu16 *hw = (vu16 *)0x04000000;
    u16 *src = (u16 *)0x03000830;

    *hw = src[0];
    *(volatile u16 *)0x0400004C = src[1];
    *(volatile u16 *)0x04000050 = src[2];
    *(volatile u16 *)0x04000052 = src[3];
    *(volatile u16 *)0x04000054 = src[4];
    *(volatile u16 *)0x04000040 = src[5];
    *(volatile u16 *)0x04000042 = src[6];
    *(volatile u16 *)0x04000044 = src[7];
    *(volatile u16 *)0x04000046 = src[8];
    *(volatile u16 *)0x04000048 = src[9];
    *(volatile u16 *)0x0400004A = src[10];
    *(volatile u16 *)0x04000008 = src[11];
    *(volatile u16 *)0x0400000A = src[12];
    *(volatile u16 *)0x0400000C = src[13];
    *(volatile u16 *)0x0400000E = src[14];
    *(volatile u16 *)0x04000010 = src[15];
    *(volatile u16 *)0x04000012 = src[16];
    *(volatile u16 *)0x04000014 = src[17];
    *(volatile u16 *)0x04000016 = src[18];
    *(volatile u16 *)0x04000018 = src[19];
    *(volatile u16 *)0x0400001A = src[20];
    *(volatile u16 *)0x0400001C = src[21];
    *(volatile u16 *)0x0400001E = src[22];
    *(volatile u16 *)0x04000020 = src[23];
    *(volatile u16 *)0x04000022 = src[24];
    *(volatile u16 *)0x04000024 = src[25];
    *(volatile u16 *)0x04000026 = src[26];
    *(volatile u16 *)0x04000028 = src[27];
    *(volatile u16 *)0x0400002A = src[28];
    *(volatile u16 *)0x0400002C = src[29];
    *(volatile u16 *)0x0400002E = src[30];
    *(volatile u16 *)0x04000030 = src[31];
    *(volatile u16 *)0x04000032 = src[32];
    *(volatile u16 *)0x04000034 = src[33];
    *(volatile u16 *)0x04000036 = src[34];
    *(volatile u16 *)0x04000038 = src[35];
    *(volatile u16 *)0x0400003A = src[36];
    *(volatile u16 *)0x0400003C = src[37];
    *(volatile u16 *)0x0400003E = src[38];
}
