/* Settings for VR9 DDR2 SDRAM controller */	
/* DDR clock: 197Mhz ; CASLAT : 4         */	

#define	MC_CCR00_VALUE	0x0000101  //                                                                                                                                                 
#define	MC_CCR01_VALUE	0x1000100  //                                                                                                                                                 
#define	MC_CCR02_VALUE	0x1010000  //                                                                                                                                                 
#define	MC_CCR03_VALUE	0x101      // 8 bank                                                                                                                                          
#define	MC_CCR04_VALUE	0x0        // ODT_additional clock  to different chip selects, was 0x1000000                                                                                  
#define	MC_CCR05_VALUE	0x1000100  // enabled priority command queue, placement logic enable, bit 0 ODT_ALT_EN (off)                                                                  
#define	MC_CCR06_VALUE	0x1000100  // placement logic enabled, 16bit mode                                                                                                             
#define	MC_CCR07_VALUE	0x1010000  // Tras lockout, command swap enable                                                                                                               
#define	MC_CCR08_VALUE	0x1000101  // CS masking - 3 not allowed, write interupt by read, bit 0 Trefresh enable                                                                       
#define	MC_CCR09_VALUE	0x1000000  // CS0 ODT on rd                                                                                                                                   
#define	MC_CCR10_VALUE	0x1000100  // RTT 75R, CS0 ODT on write                                                                                                                       
#define	MC_CCR11_VALUE	0x2000401  // 10 cols, CAS Latency - select either 3/4/5 - critical !!!, 13 rows                                                                              
#define	MC_CCR12_VALUE	0x30000    //                                                                                                                                                 
#define	MC_CCR13_VALUE	0x202      // Trtp 7.5ns ~ 2xclk 4ns, Trrd 7.5ns                                                                                                              
#define	MC_CCR14_VALUE	0x7080A0F  // CASLAT_LIN_GATE: 0x9 = 4.5 cycle, 7 = 3.5cycle, 6=3, 0xa = 0d10 = A10 selects precharge, 0xF decrement aging counter from                       
#define	MC_CCR15_VALUE	0x2040F    // max Col Address, DDR2 type, age counter down                                                                                                    
#define	MC_CCR16_VALUE	0x40000    // Phy read latency - critical !!! - was 0x30000, max Row reg                                                                                      
#define	MC_CCR17_VALUE	0x60102    // 0x6 read LAT, bit 8 UNUSED ??? page 259,                                                                                                        
#define	MC_CCR18_VALUE	0x4020002  // Trp -800 = 12.5ns, -667 = 15ns, - critical !!! - choose 4x4ns 0x4,                                                                              
#define	MC_CCR19_VALUE	0x30302    // low power mode enable/disable, write Lat 4, 0x2 write2read delay - critical !!!0x402 || 20202 crashed  - Knut 30302                             
#define	MC_CCR20_VALUE	0x5000000  // TDal = Twr+Tru 15ns+x 0x4-0x6 - critical !!! - OCD up-dwn - was 0x6000700 - Knut 8000700                                                        
#define	MC_CCR21_VALUE	0x409020A  // Twr_int write recovery 15ns ~ 0x4, Trc ~ Trrd+trpTccd 7.5ns ~0x9-0xf, Tmrd ~2ck, Tfaw 35-37,5ns ~9-10ck - critical !!!                          
#define	MC_CCR22_VALUE	0x0        //                                                                                                                                                 
#define	MC_CCR23_VALUE	0xA020000  // Tras_min row activate Tras-Trp like Tfaw 10ck - critical !!! , Tmod 0, DLL reset adjust 2                                                       
#define	MC_CCR24_VALUE	0x4062004  // EMR1 0x0406 - 4 rdqs enable, 6 = RTT 75R weakdrive DIC, 0x2004 - Trfc 127,5ns ~ 0x20 = 0d32, Trcd_int 0x4 ras to cas delay (min) - critical !!! 
#define	MC_CCR25_VALUE	0x800406   // EMRS2_D0 A(7)=SRF & EMRS1_Data1 copy of EMR1_Data0 above                                                                                        
#define	MC_CCR26_VALUE	0x80       // EMRS3_D0 & EMRS2_D1 copy from above                                                                                                             
#define	MC_CCR27_VALUE	0x6420000  // MRS_D0 & EMRS3_D1 - (0x6520000), Knut 6420000) - 2 = sequential burst length = 4, 4 CAS latency 4 (3=3), 6 = tWr write recovery 4 cycle         
#define	MC_CCR28_VALUE	0x0632     // MRS_D1                                                                                                                                          
#define	MC_CCR29_VALUE	0x0        //                                                                                                                                                 
#define	MC_CCR30_VALUE	0x79E      // TRef refresh cycles 0x79E = 0xd1950 * 4ns = 7.8us refresh period   - align for clock frequency!!!                                               
#define	MC_CCR31_VALUE	0x0        //                                                                                                                                                 
#define	MC_CCR32_VALUE	0x0        //                                                                                                                                                 
#define	MC_CCR33_VALUE	0x640000   // Tcpd typ 400ns, 0x100 = 0d64                                                                                                                    
#define	MC_CCR34_VALUE	0x200C8    // TPdex 0x20, Tdll 0xC8 = 0d200 clock cycles needed per datasheet                                                                                 
#define	MC_CCR35_VALUE	0x2C3E81   // TxSnr = tRFC + 10ns = 173.5ns = 0x2C = 0d44, Txas_max row active time 0x3E81 = 0d16001 64ms                                                     
#define	MC_CCR36_VALUE	0xC8       // Txsr exit self refresh 0d200 clockcycles                                                                                                        
#define	MC_CCR37_VALUE	0xC350     // Tinit 200us typ. 50000*4ns = 200us                                                                                                              
#define	MC_CCR38_VALUE	0x0        // Phy test                                                                                                                                        
#define	MC_CCR39_VALUE	0x141F04   // Knut                                                                                                                                            
#define	MC_CCR40_VALUE	0x142704   // Knut                                                                                                                                            
#define	MC_CCR41_VALUE	0x141B42   // Knut                                                                                                                                            
#define	MC_CCR42_VALUE	0x141B42   // Knut                                                                                                                                            
#define	MC_CCR43_VALUE	0x566004   // Knut                                                                                                                                            
#define	MC_CCR44_VALUE	0x566004   // Knut                                                                                                                                            
#define	MC_CCR45_VALUE	0x565F17   // Knut                                                                                                                                            
#define	MC_CCR46_VALUE	0x565F17   // Knut                                                                                                                                            
#define	MC_CCR47_VALUE	0x0        //                                                                                                                                                 
#define	MC_CCR48_VALUE	0x0        //                                                                                                                                                 
#define	MC_CCR49_VALUE	0x0        //                                                                                                                                                 
#define	MC_CCR50_VALUE	0x0        //                                                                                                                                                 
#define	MC_CCR51_VALUE	0x0        //                                                                                                                                                 
#define	MC_CCR52_VALUE	0x133      // ODT 75R bit12=0, DDR2 bit 8 = 1, dont care                                                                                                      
#define	MC_CCR53_VALUE	0xF3014B27 //                                                                                                                                                 
#define	MC_CCR54_VALUE	0xF3014B27 //                                                                                                                                                 
#define	MC_CCR55_VALUE	0xF3014B27 //                                                                                                                                                 
#define	MC_CCR56_VALUE	0xF3014B27 //                                                                                                                                                 
#define	MC_CCR57_VALUE	0x7C00301  //                                                                                                                                                 
#define	MC_CCR58_VALUE	0x7C00301  //                                                                                                                                                 
#define	MC_CCR59_VALUE	0x7C00301  //                                                                                                                                                 
#define	MC_CCR60_VALUE	0x7C00301  //                                                                                                                                                 
#define	MC_CCR61_VALUE	0x4        // read data valid delay not used                                                                                                                  
