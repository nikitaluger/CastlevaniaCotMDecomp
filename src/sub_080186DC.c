extern u8 D_0866D67C[];
extern u8 D_0866D68C[];
extern u8 D_0866D69C[];
void _call_via_r1(void *, void *);

void sub_0801AF90(void *arg0)
;
                       
                               
            

                           
                           
                           
                                         
                                                

                             
                                                                  

                             
     
                          
                            
                                                                                             
     

                                                
 

void sub_0801B300(void *arg0)
;
                       
                               
            

                           
                           
                           
                                         
                                                

                             
                                                                  

                             
     
                          
                            
                                                                                             
     

                                                
 

void sub_0801B55C(void *arg0)
;
                       
                               
            

                           
                           
                           
                                         
                                                

                             
                                                                  

                             
     
                          
                            
                                                                                             
     

                                                
 

void sub_080186DC(u16 *a, s16 b)
{
    s32 v = *a - b;
    *a = (u16)v;
    if ((s32)((u16)v << 16) <= 0x03E70000)
        *a = 1000;
}
