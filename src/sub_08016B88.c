extern u32 gScriptCmdCallbackTable;

void startScriptStep(void *, void *, u32);

void sub_080171A4(void *arg0)
;
                 
                                
                       

                                                  
                                     
     
                                
                                   
                                                       
                                                                 
     
 

void sub_08016B88(void)
{
    u32 *base = (u32 *)0x020279D0;
    u32 *node = *(u32 **)((u8 *)base + 8);
    u32 *r3 = base;

    if (node != 0)
    {
        do
        {
            u32 *next = *(u32 **)((u8 *)node + 4);
            node[0] = 0;
            node[1] = 0;
            node = next;
        } while (node != 0);
    }
    r3[2] = 0;
    ((u8 *)r3)[1] = 0;
}
