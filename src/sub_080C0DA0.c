s32 sub_08000BA4(u8 *arg0, u32 arg1) ;
                                
                           
                       
                                
               
                          
                  
                                
                     
                                     
                                 
                                                                 
                                                          
     
                            
 

extern void sub_080C0020(void *, s32);

void sub_080C0B70(void *arg0) ;
                                        
                          
             
              
                                            
                                               
                                    
                                        
                         
                
                                      
                    
                          
                                 
         
                                                 
     
 

void sub_080C0DA0(u8 arg0) {
    u8 *r1;
    u8 v;
    switch (arg0) {
    case 1:
        r1 = (u8 *)0x04000063;
        *r1 = 8;
        r1 += 2;
        v = 0x80;
        break;
    case 2:
        r1 = (u8 *)0x04000069;
        *r1 = 8;
        r1 += 4;
        v = 0x80;
        break;
    case 3:
        r1 = (u8 *)0x04000070;
        v = 0;
        break;
    default:
        r1 = (u8 *)0x04000079;
        *r1 = 8;
        r1 += 4;
        v = 0x80;
        break;
    }
    *r1 = v;
}

void sub_080C1274(void *arg0, u16 arg1) ;
                                                    
                 
                                           
                                                            
                                                
     
 
