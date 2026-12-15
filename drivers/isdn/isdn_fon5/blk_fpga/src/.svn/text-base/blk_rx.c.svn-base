/*-------------------------------------------------------------------------------------------------------------------*\
 *
 * $Id$
 *
 * $Log$
 *
\*-------------------------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------------------------------------*\
 * include
\*-------------------------------------------------------------------------------------------------------------------*/
#include "blk_priv.h"
#include "blk.h"
#include "blk_pcm.h"
#include "debug.h"

/*-------------------------------------------------------------------------------------------------------------------*\
 * empfangene Daten verarbeiten
\*-------------------------------------------------------------------------------------------------------------------*/
void Block_Rx(unsigned int Chan, unsigned char* RxBuffer, unsigned int RxCount, unsigned int Flags)
{
    if (Block_InitStatus != INIT_OK || Block_Active[Chan] == FALSE)
        return;

    D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_TRACE,
                 ("[%x]BLK: rx[%d], START=%d END=%d ERROR=%d \n",
                  ChanToBChan(Chan), RxCount, (Flags & FRAME_START) ? 1 : 0,
                                              (Flags & FRAME_END) ? 1 : 0,
                                              (Flags & FRAME_ERROR) ? 1 : 0));
    /* aktueller Block unvollständig? */
    if ((Block_Proto[Chan] == BLK_PROTO_HDLC) && (Block_RxLength[Chan] != 0) && (Flags & FRAME_START))
    {
        D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_WARNING,
                     ("[%x]BLK: FRAME_START without FRAME_END: %d bytes lost!",
                      ChanToBChan(Chan), Block_RxLength[Chan]));
        Block_RxLength[Chan] = 0;
    }
    
    /* Daten übernehmen */
    if (RxCount > 0) 
    {
        if (RxCount > Block_BuffSize - Block_RxLength[Chan]) /* Puffer zu klein? */
        {
            RxCount = Block_BuffSize - Block_RxLength[Chan];
            D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_ERROR,
                         ("[%x]BLK: RxBuffer overflow, data lost!", ChanToBChan(Chan)));
            Block_RxError[Chan] = TRUE;
        }
        memcpy(&Block_RxBuffer[Chan][Block_RxLength[Chan]], RxBuffer, RxCount);
        Block_RxLength[Chan] += RxCount;
    }

    /* Status prüfen */
    if (Flags & FRAME_ERROR)
    {
        Block_RxError[Chan] = TRUE;
        D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_ERROR,
                     ("[%x]BLK: RxBuffer frame error, data lost!", ChanToBChan(Chan)));
    }

    /* weiterleiten nach oben an Ebene 1 */
    if ((Flags & FRAME_END) || (Block_Proto[Chan] != BLK_PROTO_HDLC))
    {
        if (Block_RxFlush[Chan] == FALSE)
        {
            BCHAN BChan = ChanToBChan(Chan);
			if (BChan != NO_CHAN)
            {
    			/* SIP_LOOP */
            	if (Block_SIPLoopBChan[Chan] != NO_CHAN)
                {
        			unsigned int SIP_ANDCount = 0;
        			while (SIP_ANDCount < Block_RxLength[Chan])
                    {
						if (Block_SIPLoopTxLength[Chan] == 0)
                        {
							if (E1_TxFunc != NULL)
								E1_TxFunc(Block_SIPLoopBChan[Chan], &Block_SIPLoopTxBuffer[Chan], &Block_SIPLoopTxLength[Chan]);
							if (Block_SIPLoopTxLength[Chan] == 0) break;
#if !defined(PLC) /* das Leben einfach machen */
                			if (Block_SIPLoop_Proto[Block_SIPLoopBChan[Chan]] == BLK_PROTO_TRANSP_LINEAR) {
                				/* toll schon 16Bit Daten */
                			} else {
#error Not implemented -> Set PLC!!!
               				}
#endif /*--- #if !defined(PLC) ---*/
 						}
#if !defined(PLC) && 0 /* dieser nicht mehr auftretende Sonderfall wird 3 Zeilen hoeher gehandelt */
						/*--- Telefonie Daten immer als PCM ---*/
                		if(Block_Proto[Chan] == BLK_PROTO_TRANSP_LINEAR) {
							unsigned int PCMLoopLength;
							PCMLoopLength = (Block_RxLength[Chan] - SIP_ANDCount) / 2; 
							if ((Block_SIPLoopTxBuffer[Chan][0] == (unsigned char)0xFFU) &&
								(Block_SIPLoopTxBuffer[Chan][(Block_SIPLoopTxLength[Chan]-1)] == (unsigned char)0xFFU)) {
								if (PCMLoopLength <= Block_SIPLoopTxLength[Chan]) {
									Block_SIPLoopTxBuffer[Chan] += PCMLoopLength;
									Block_SIPLoopTxLength[Chan]	-= PCMLoopLength;
									break;
								} else {
									SIP_ANDCount += (Block_SIPLoopTxLength[Chan]*2);
									Block_SIPLoopTxLength[Chan]	= 0;
								}
							} else {
								if (PCMLoopLength <= Block_SIPLoopTxLength[Chan]) {
									Block_PCM8to16((signed short *)(&Block_RxBuffer[Chan][SIP_ANDCount]),
												   (unsigned char*)Block_SIPLoopTxBuffer[Chan], PCMLoopLength);
									Block_SIPLoopTxBuffer[Chan] += PCMLoopLength;
									Block_SIPLoopTxLength[Chan]	-= PCMLoopLength;
									break;
								} else {
									SIP_ANDCount += Block_PCM8to16((signed short *)(&Block_RxBuffer[Chan][SIP_ANDCount]),
																   (unsigned char*)Block_SIPLoopTxBuffer[Chan], Block_SIPLoopTxLength[Chan]);
									Block_SIPLoopTxLength[Chan]	= 0;
								}
							}
						} else {
							Block_RxBuffer[Chan][SIP_ANDCount] &= Block_SIPLoopTxBuffer[Chan][0];
							SIP_ANDCount++;
							Block_SIPLoopTxBuffer[Chan]++;
							Block_SIPLoopTxLength[Chan]--;
						}
#else/*--- #if !defined(PLC) ---*/
                        /*--- Daten vom Telefon kommen hier durch PLC immer als 16 Bit ---*/ 
                		if(Block_Proto[Chan] == BLK_PROTO_TRANSP_LINEAR) {
                            unsigned int LoopLength;
                            LoopLength = (Block_RxLength[Chan] - SIP_ANDCount); 
							if ((*((short *)Block_SIPLoopTxBuffer[Chan]) == (short)0x350) &&
							    (*((short *)(&Block_SIPLoopTxBuffer[Chan][Block_SIPLoopTxLength[Chan] - 2])) == (short)0x350)) {
                                if (LoopLength <= Block_SIPLoopTxLength[Chan]) {
									Block_SIPLoopTxBuffer[Chan] += LoopLength;
									Block_SIPLoopTxLength[Chan]	-= LoopLength;
									break;
								} else {
									SIP_ANDCount += Block_SIPLoopTxLength[Chan];
									Block_SIPLoopTxLength[Chan]	= 0;
								}
							} else {
								if (LoopLength <= Block_SIPLoopTxLength[Chan]) {
                                    memcpy((&Block_RxBuffer[Chan][SIP_ANDCount]), (unsigned char*)Block_SIPLoopTxBuffer[Chan], LoopLength);
									Block_SIPLoopTxBuffer[Chan] += LoopLength;
									Block_SIPLoopTxLength[Chan]	-= LoopLength;
									break;
								} else {
                                    memcpy((&Block_RxBuffer[Chan][SIP_ANDCount]), (unsigned char*)Block_SIPLoopTxBuffer[Chan], Block_SIPLoopTxLength[Chan]);
									SIP_ANDCount += Block_SIPLoopTxLength[Chan];
									Block_SIPLoopTxLength[Chan]	= 0;
								}
                            }
                    	} else {
                            unsigned int LoopLength;
                            LoopLength = (Block_RxLength[Chan] - SIP_ANDCount) * 2; 
							if ((*((short *)Block_SIPLoopTxBuffer[Chan]) == (short)0x350) &&
							    (*((short *)(&Block_SIPLoopTxBuffer[Chan][Block_SIPLoopTxLength[Chan] - 2])) == (short)0x350)) {
                                if (LoopLength <= Block_SIPLoopTxLength[Chan]) {
									Block_SIPLoopTxBuffer[Chan] += LoopLength;
									Block_SIPLoopTxLength[Chan]	-= LoopLength;
									break;
								} else {
									SIP_ANDCount += (Block_SIPLoopTxLength[Chan]/2);
									Block_SIPLoopTxLength[Chan]	= 0;
								}
							} else {
								if (LoopLength <= Block_SIPLoopTxLength[Chan]) {
                                    Block_PCM16to8((&Block_RxBuffer[Chan][SIP_ANDCount]), (unsigned short*)(Block_SIPLoopTxBuffer[Chan]), LoopLength);
									Block_SIPLoopTxBuffer[Chan] += LoopLength;
									Block_SIPLoopTxLength[Chan]	-= LoopLength;
									break;
								} else {
                                    SIP_ANDCount += Block_PCM16to8((&Block_RxBuffer[Chan][SIP_ANDCount]), (unsigned short*)(Block_SIPLoopTxBuffer[Chan]), Block_SIPLoopTxLength[Chan]);
									Block_SIPLoopTxLength[Chan]	= 0;
								}
                            }
                        }
#endif/*--- #else ---*//*--- #if !defined(PLC) ---*/
					}
				}

                if (Block_Proto[Chan] < BLK_PROTO_HOLDTONE)
                {
                    if (E1_RxFunc != NULL)
                    {
                        E1_RxFunc(ChanToBChan(Chan),
                                  Block_RxBuffer[Chan],
                                  Block_RxLength[Chan],
                                   (Flags & FRAME_END) ? BLK_BS_END : BLK_BS_CONT);
                    }
                }
            }
        }
        else
        {
            D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_INFO,
                         ("[%x]BLK: RxFlush, %d bytes dropped", ChanToBChan(Chan), Block_RxLength[Chan]));
        }
        Block_RxLength[Chan] = 0;     /* Empfangspuffer neu initialisieren */
        Block_RxError[Chan] = FALSE;  /* Fehler löschen (wurde gemeldet)   */
        Block_RxFlush[Chan] = FALSE;  /* neuer HDLC-Frame: Flush beendet   */
    }
}

