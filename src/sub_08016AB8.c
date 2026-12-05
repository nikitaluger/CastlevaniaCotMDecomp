extern u32 gScriptCmdCallbackTable;
extern u8 D_020279D0[];
extern u8 D_020207C0[];

void startScriptStep(void *, void *, u32);
void *sub_08016AB8(void);

void sub_08016B88(void)
;
                        
                              
                

                
     
                   
          
         
                                       
                            
                                  
                     
                          
     
                         
                        
 

void sub_080171A4(void *arg0)
;
                  
                                 
                       

                                                  
                                     
     
                                
                                   
                                                         
                                                                   
     
 

void *sub_08016AD8(void *arg0)
;
                  
                            
           
           

                
                 

                                  
                    
                   
     
                                    
                      
                  
                  
     
                
                              
        
                              

                    
                         
                                          
              
 

void *sub_08016AB8(void)
{
    s32 r2 = 0;
    u8 *r1 = D_020207C0;

    while (r2 <= 0x7F)
    {
        if (*(u32 *)r1 == 0)
            return r1;
        r1 += 8;
        r2++;
    }
    return 0;
}
