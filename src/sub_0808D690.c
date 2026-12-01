extern void copyBytes(void *, void *, u32);
extern void sub_080C31E0(void *);
extern void *spawnBudgetedEffect(void *, s32);

struct S_02025FF0_1874 { u8 _pad[0x1874]; u32 v; };
extern struct S_02025FF0_1874 gMainWorkspace;
extern u8 gCameraState[];

void sub_0808D690(u32 arg0, u32 *arg1, u32 arg2) {
    u32 v;
    switch (arg0) {
    case 0:
    case 2:
        v = *arg1;
        if (v < arg2) v = 0;
        else v -= arg2;
        *arg1 = v;
        break;
    case 1:
    case 3:
        v = *arg1 + arg2;
        if (v > (0xF0 << 16)) {
            *arg1 = 0xF0 << 16;
            break;
        }
        *arg1 = v;
        break;
    }
}

void buildScriptedEffectOptionMask(void *arg0) ;
              
                 
           
          
                         
                                          
                                            
                              
                           
                         
         
                  
     
                                    
 

void sub_0808D858(void *arg0) ;
                                  
                                                       
                                     
                                                 
                                        
                           
     
 

void *sub_0808DBB4(s32 arg0, s32 arg1, u16 arg2) ;
                                                                   
                 
              
                                        
                                        
                           
                         
                           
                 
     
                
 
