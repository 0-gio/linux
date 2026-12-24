/*
 * $Id: sicoef.h 1.8 2001/01/22 10:52:17Z Strevisany Exp $

 * $Log: sicoef.h $
 * Revision 1.8  2001/01/22 10:52:17Z  Strevisany
 * Levelmeter Funktion fuer Babyfone
 * Revision 1.7  2000/11/07 13:44:18Z  Strevisany
 * DUSLIC Unterst¸tzung
 * Revision 1.6  2000/03/02 13:31:45Z  Strevisany
 * CLIP fuer GB und Time fuer alle V23-Versionen
 * Revision 1.5  2000/02/24 15:26:03Z  Strevisany
 * Allert Tone f¸r CLIP mit 'T'  bei SetDTMF dazu
 * Revision 1.4  1999/09/23 15:28:29Z  Strevisany
 * neue Koeffizienten fuer -3/10dBr
 * Revision 1.3  1998/07/13 12:00:35Z  ooseven
 * Init Fehler bei abhehobenen Hoerer behoben
 * Revision 1.2  1998/06/11 15:11:06  ooseven
 * Versions ID's eingefuehrt
*/
/**************************************************************************** 
 * Deklaration der Werte fÅr die SICOFI-Initialisierung                     *
 * SOP[x]: Status Operation fÅr Kanal x                                     * 
 * XOPW: Extended Operation (write)                                         * 
 * COPxfff: Coefficient Operation Kanal x, Filter fff                       * 
 * Kommando und Adresse wird mit erstem Byte gewÑhlt                        * 
 ****************************************************************************/

/*===========================Exporte========================================*/
typedef BYTE __COEF8[9];
typedef BYTE __COEF4[5];
typedef __COEF8 _COEF8[28];
typedef __COEF4 _COEF4[8];
#pragma data_seg("SICOFIDATA","FAR_DATA")
/*  SOP Write +6 Bytes                                  , CR5,        CR4, CR3, CR2, CR1, CR0 */
BYTE                                    SOP[4][7]={{0x15,0x80,OFFTIMESLOT,0x00,CR2_NORMAL,0x00,0xfc},
                                                   {0x55,0x81,OFFTIMESLOT,0x00,CR2_NORMAL,0x00,0xfd},
                                                   {0x95,0x82,OFFTIMESLOT,0x00,CR2_NORMAL,0x00,0xfe},
                                                   {0xd5,0x83,OFFTIMESLOT,0x00,CR2_NORMAL,0x00,0xff}};
/*  XOP Write +8 Bytes                                  , XR7, XR6, XR5, XR4, XR3, XR2, XR1, XR0 */
BYTE XOPW[9]={0x1f                                      ,0x00,0x00,0x00,0x0a,0xff,0xff,0x00,0x00};
/*==========================================================================*/
#pragma message("\nNL SICOFI Coefficents 0/-7dbr!")
/*==================Lokale Variablen und Funktionen=========================*/
/*  COP1 TH Write +8 Bytes                               ,COE7,COE6,COE5,COE4,COE3,COE2,COE1,COE0 */
_COEF8                                   COEF8_NL = {{0x00,0x80,0x32,0xC8,0x84,0xA4,0x08,0x9B,0x30},
                                                    {0x01,0x00,0x92,0x33,0xC0,0x42,0x34,0x85,0x58},
                                                    {0x02,0x00,0x08,0xF8,0xF5,0xB2,0xD4,0x34,0x24},
/*  COP2 TH Write +8 Bytes                               ,COE7,COE6,COE5,COE4,COE3,COE2,COE1,COE0 */
                                                    {0x40,0x80,0x32,0xC8,0x84,0xA4,0x08,0x9B,0x30},
                                                    {0x41,0x00,0x92,0x33,0xC0,0x42,0x34,0x85,0x58},
                                                    {0x42,0x00,0x08,0xF8,0xF5,0xB2,0xD4,0x34,0x24},
/*  COP3 TH Write +8 Bytes                               ,COE7,COE6,COE5,COE4,COE3,COE2,COE1,COE0 */
                                                    {0x80,0x80,0x32,0xC8,0x84,0xA4,0x08,0x9B,0x30},
                                                    {0x81,0x00,0x92,0x33,0xC0,0x42,0x34,0x85,0x58},
                                                    {0x82,0x00,0x08,0xF8,0xF5,0xB2,0xD4,0x34,0x24},
/*  COP4 TH Write +8 Bytes                               ,COE7,COE6,COE5,COE4,COE3,COE2,COE1,COE0 */
                                                    {0xc0,0x80,0x32,0xC8,0x84,0xA4,0x08,0x9B,0x30},
                                                    {0xc1,0x00,0x92,0x33,0xC0,0x42,0x34,0x85,0x58},
                                                    {0xc2,0x00,0x08,0xF8,0xF5,0xB2,0xD4,0x34,0x24},
/*  COP1 IM Write +8 Bytes                               ,COE7,COE6,COE5,COE4,COE3,COE2,COE1,COE0 */
                                                    {0x04,0x04,0xCA,0xBA,0xBA,0xB2,0xA4,0xB0,0x00},
                                                    {0x05,0x79,0xD6,0x00,0x07,0x94,0x72,0x70,0x08},
/*  COP2 IM Write +8 Bytes                               ,COE7,COE6,COE5,COE4,COE3,COE2,COE1,COE0 */
                                                    {0x44,0x04,0xCA,0xBA,0xBA,0xB2,0xA4,0xB0,0x00},
                                                    {0x45,0x79,0xD6,0x00,0x07,0x94,0x72,0x70,0x08},
/*  COP3 IM Write +8 Bytes                               ,COE7,COE6,COE5,COE4,COE3,COE2,COE1,COE0 */
                                                    {0x84,0x04,0xCA,0xBA,0xBA,0xB2,0xA4,0xB0,0x00},
                                                    {0x85,0x79,0xD6,0x00,0x07,0x94,0x72,0x70,0x08},
/*  COP4 IM Write +8 Bytes                               ,COE7,COE6,COE5,COE4,COE3,COE2,COE1,COE0 */
                                                    {0xc4,0x04,0xCA,0xBA,0xBA,0xB2,0xA4,0xB0,0x00},
                                                    {0xc5,0x79,0xD6,0x00,0x07,0x94,0x72,0x70,0x08},
/*  COP1 FRX Write +8 Bytes                              ,COE7,COE6,COE5,COE4,COE3,COE2,COE1,COE0 */
                                                    {0x06,0x03,0x8F,0x58,0xFB,0x8F,0xDA,0xB0,0x08},
/*  COP2 FRX Write +8 Bytes                              ,COE7,COE6,COE5,COE4,COE3,COE2,COE1,COE0 */
                                                    {0x46,0x03,0x8F,0x58,0xFB,0x8F,0xDA,0xB0,0x08},
/*  COP3 FRX Write +8 Bytes                              ,COE7,COE6,COE5,COE4,COE3,COE2,COE1,COE0 */
                                                    {0x86,0x03,0x8F,0x58,0xFB,0x8F,0xDA,0xB0,0x08},
/*  COP4 FRX Write +8 Bytes                              ,COE7,COE6,COE5,COE4,COE3,COE2,COE1,COE0 */
                                                    {0xc6,0x03,0x8F,0x58,0xFB,0x8F,0xDA,0xB0,0x08},
/*  COP1 FRR Write +8 Bytes                              ,COE7,COE6,COE5,COE4,COE3,COE2,COE1,COE0 */
                                                    {0x07,0x07,0x92,0xFA,0x35,0xA3,0xB3,0x30,0x08},
/*  COP2 FRR Write +8 Bytes                              ,COE7,COE6,COE5,COE4,COE3,COE2,COE1,COE0 */
                                                    {0x47,0x07,0x92,0xFA,0x35,0xA3,0xB3,0x30,0x08},
/*  COP3 FRR Write +8 Bytes                              ,COE7,COE6,COE5,COE4,COE3,COE2,COE1,COE0 */
                                                    {0x87,0x07,0x92,0xFA,0x35,0xA3,0xB3,0x30,0x08},
/*  COP4 FRR Write +8 Bytes                              ,COE7,COE6,COE5,COE4,COE3,COE2,COE1,COE0 */
                                                    {0xc7,0x07,0x92,0xFA,0x35,0xA3,0xB3,0x30,0x08}};
/*  COP1 AX Write +4 Bytes                               ,COE3,COE2,COE1,COE0 */
_COEF4                                  COEF4_NL  = {{0x08,0x12,0x42,0x24,0x3A},
/*  COP2 AX Write +4 Bytes                               ,COE3,COE2,COE1,COE0 */
                                                    {0x48,0x12,0x42,0x24,0x3A},
/*  COP3 AX Write +4 Bytes                               ,COE3,COE2,COE1,COE0 */
                                                    {0x88,0x12,0x42,0x24,0x3A},
/*  COP4 AX Write +4 Bytes                               ,COE3,COE2,COE1,COE0 */
                                                    {0xc8,0x12,0x42,0x24,0x3A},
/*  COP1 AR Write +4 Bytes                               ,COE3,COE2,COE1,COE0 */
                                                    {0x09,0xE6,0x77,0xA2,0xA2},
/*  COP2 AR Write +4 Bytes                               ,COE3,COE2,COE1,COE0 */
                                                    {0x49,0xE6,0x77,0xA2,0xA2},
/*  COP3 AR Write +4 Bytes                               ,COE3,COE2,COE1,COE0 */
                                                    {0x89,0xE6,0x77,0xA2,0xA2},
/*  COP4 AR Write +4 Bytes                               ,COE3,COE2,COE1,COE0 */
                                                    {0xc9,0xE6,0x77,0xA2,0xA2}};
/*==========================================================================*/
#if !defined(QVOX1)
#if 0
#pragma message("German SICOFI Coefficents 0/-7dbr!\n")
/*==================Lokale Variablen und Funktionen=========================*/
/*  COP1 TH Write +8 Bytes                               ,COE7,COE6,COE5,COE4,COE3,COE2,COE1,COE0 */
_COEF8                                  COEF8    = {{0x00,0x80,0x32,0xc8,0x84,0x40,0x08,0x9b,0x30},
                                                    {0x01,0x01,0xad,0x3b,0x50,0x7a,0xa3,0x86,0x30},
                                                    {0x02,0x00,0x08,0x43,0x2c,0xa3,0x2a,0x24,0x22},
/*  COP2 TH Write +8 Bytes                               ,COE7,COE6,COE5,COE4,COE3,COE2,COE1,COE0 */
                                                    {0x40,0x80,0x32,0xc8,0x84,0x40,0x08,0x9b,0x30},
                                                    {0x41,0x01,0xad,0x3b,0x50,0x7a,0xa3,0x86,0x30},
                                                    {0x42,0x00,0x08,0x43,0x2c,0xa3,0x2a,0x24,0x22},
/*  COP3 TH Write +8 Bytes                               ,COE7,COE6,COE5,COE4,COE3,COE2,COE1,COE0 */
                                                    {0x80,0x80,0x32,0xc8,0x84,0x40,0x08,0x9b,0x30},
                                                    {0x81,0x01,0xad,0x3b,0x50,0x7a,0xa3,0x86,0x30},
                                                    {0x82,0x00,0x08,0x43,0x2c,0xa3,0x2a,0x24,0x22},
/*  COP4 TH Write +8 Bytes                               ,COE7,COE6,COE5,COE4,COE3,COE2,COE1,COE0 */
                                                    {0xc0,0x80,0x32,0xc8,0x84,0x40,0x08,0x9b,0x30},
                                                    {0xc1,0x01,0xad,0x3b,0x50,0x7a,0xa3,0x86,0x30},
                                                    {0xc2,0x00,0x08,0x43,0x2c,0xa3,0x2a,0x24,0x22},
/*  COP1 IM Write +8 Bytes                               ,COE7,COE6,COE5,COE4,COE3,COE2,COE1,COE0 */
                                                    {0x04,0x01,0xab,0xa2,0x38,0xac,0x8b,0xa0,0x00},
                                                    {0x05,0x17,0x21,0x00,0x07,0xbb,0x72,0x70,0x08},
/*  COP2 IM Write +8 Bytes                               ,COE7,COE6,COE5,COE4,COE3,COE2,COE1,COE0 */
                                                    {0x44,0x01,0xab,0xa2,0x38,0xac,0x8b,0xa0,0x00},
                                                    {0x45,0x17,0x21,0x00,0x07,0xbb,0x72,0x70,0x08},
/*  COP3 IM Write +8 Bytes                               ,COE7,COE6,COE5,COE4,COE3,COE2,COE1,COE0 */
                                                    {0x84,0x01,0xab,0xa2,0x38,0xac,0x8b,0xa0,0x00},
                                                    {0x85,0x17,0x21,0x00,0x07,0xbb,0x72,0x70,0x08},
/*  COP4 IM Write +8 Bytes                               ,COE7,COE6,COE5,COE4,COE3,COE2,COE1,COE0 */
                                                    {0xc4,0x01,0xab,0xa2,0x38,0xac,0x8b,0xa0,0x00},
                                                    {0xc5,0x17,0x21,0x00,0x07,0xbb,0x72,0x70,0x08},
/*  COP1 FRX Write +8 Bytes                              ,COE7,COE6,COE5,COE4,COE3,COE2,COE1,COE0 */
                                                    {0x06,0x05,0x8f,0xf9,0x2f,0xe2,0xc2,0xb0,0x08},
/*  COP2 FRX Write +8 Bytes                              ,COE7,COE6,COE5,COE4,COE3,COE2,COE1,COE0 */
                                                    {0x46,0x05,0x8f,0xf9,0x2f,0xe2,0xc2,0xb0,0x08},
/*  COP3 FRX Write +8 Bytes                              ,COE7,COE6,COE5,COE4,COE3,COE2,COE1,COE0 */
                                                    {0x86,0x05,0x8f,0xf9,0x2f,0xe2,0xc2,0xb0,0x08},
/*  COP4 FRX Write +8 Bytes                              ,COE7,COE6,COE5,COE4,COE3,COE2,COE1,COE0 */
                                                    {0xc6,0x05,0x8f,0xf9,0x2f,0xe2,0xc2,0xb0,0x08},
/*  COP1 FRR Write +8 Bytes                              ,COE7,COE6,COE5,COE4,COE3,COE2,COE1,COE0 */
                                                    {0x07,0x07,0xab,0xe2,0xa4,0x2a,0x9b,0xc0,0x08},
/*  COP2 FRR Write +8 Bytes                              ,COE7,COE6,COE5,COE4,COE3,COE2,COE1,COE0 */
                                                    {0x47,0x07,0xab,0xe2,0xa4,0x2a,0x9b,0xc0,0x08},
/*  COP3 FRR Write +8 Bytes                              ,COE7,COE6,COE5,COE4,COE3,COE2,COE1,COE0 */
                                                    {0x87,0x07,0xab,0xe2,0xa4,0x2a,0x9b,0xc0,0x08},
/*  COP4 FRR Write +8 Bytes                              ,COE7,COE6,COE5,COE4,COE3,COE2,COE1,COE0 */
                                                    {0xc7,0x07,0xab,0xe2,0xa4,0x2a,0x9b,0xc0,0x08}};
/*  COP1 AX Write +4 Bytes                               ,COE3,COE2,COE1,COE0 */
_COEF4                                  COEF4    = {{0x08,0x13,0x36,0x17,0x94},
/*  COP2 AX Write +4 Bytes                               ,COE3,COE2,COE1,COE0 */
                                                    {0x48,0x13,0x36,0x17,0x94},
/*  COP3 AX Write +4 Bytes                               ,COE3,COE2,COE1,COE0 */
                                                    {0x88,0x13,0x36,0x17,0x94},
/*  COP4 AX Write +4 Bytes                               ,COE3,COE2,COE1,COE0 */
                                                    {0xc8,0x13,0x36,0x17,0x94},
/*  COP1 AR Write +4 Bytes                               ,COE3,COE2,COE1,COE0 */
                                                    {0x09,0xe6,0x72,0x9a,0xa3},
/*  COP2 AR Write +4 Bytes                               ,COE3,COE2,COE1,COE0 */
                                                    {0x49,0xe6,0x72,0x9a,0xa3},
/*  COP3 AR Write +4 Bytes                               ,COE3,COE2,COE1,COE0 */
                                                    {0x89,0xe6,0x72,0x9a,0xa3},
/*  COP4 AR Write +4 Bytes                               ,COE3,COE2,COE1,COE0 */
                                                    {0xc9,0xe6,0x72,0x9a,0xa3}};
#else /*#if 0*/
#pragma message("German SICOFI Coefficents +3/-10dbr!\n")
/*==================Lokale Variablen und Funktionen=========================*/
/*  COP1 TH Write +8 Bytes                               ,COE7,COE6,COE5,COE4,COE3,COE2,COE1,COE0 */
_COEF8                                  COEF8    = {{0x00,0x80,0x32,0xC8,0x81,0xCE,0x08,0x9B,0x30},
                                                    {0x01,0x02,0x42,0x3B,0x40,0x58,0xBA,0x81,0xB4},
                                                    {0x02,0x00,0x08,0x4B,0x2F,0x42,0x3A,0x23,0x3A},
/*  COP2 TH Write +8 Bytes                               ,COE7,COE6,COE5,COE4,COE3,COE2,COE1,COE0 */
                                                    {0x40,0x80,0x32,0xC8,0x81,0xCE,0x08,0x9B,0x30},
                                                    {0x41,0x02,0x42,0x3B,0x40,0x58,0xBA,0x81,0xB4},
                                                    {0x42,0x00,0x08,0x4B,0x2F,0x42,0x3A,0x23,0x3A},
/*  COP3 TH Write +8 Bytes                               ,COE7,COE6,COE5,COE4,COE3,COE2,COE1,COE0 */
                                                    {0x80,0x80,0x32,0xC8,0x81,0xCE,0x08,0x9B,0x30},
                                                    {0x81,0x02,0x42,0x3B,0x40,0x58,0xBA,0x81,0xB4},
                                                    {0x82,0x00,0x08,0x4B,0x2F,0x42,0x3A,0x23,0x3A},
/*  COP4 TH Write +8 Bytes                               ,COE7,COE6,COE5,COE4,COE3,COE2,COE1,COE0 */
                                                    {0xC0,0x80,0x32,0xC8,0x81,0xCE,0x08,0x9B,0x30},
                                                    {0xC1,0x02,0x42,0x3B,0x40,0x58,0xBA,0x81,0xB4},
                                                    {0xC2,0x00,0x08,0x4B,0x2F,0x42,0x3A,0x23,0x3A},
/*  COP1 IM Write +8 Bytes                               ,COE7,COE6,COE5,COE4,COE3,COE2,COE1,COE0 */
                                                    {0x04,0x01,0xAB,0xA2,0x38,0xAC,0x8B,0xA0,0x00},
                                                    {0x05,0x17,0x21,0x00,0x07,0xBB,0x72,0x70,0x08},
/*  COP2 IM Write +8 Bytes                               ,COE7,COE6,COE5,COE4,COE3,COE2,COE1,COE0 */
                                                    {0x44,0x01,0xAB,0xA2,0x38,0xAC,0x8B,0xA0,0x00},
                                                    {0x45,0x17,0x21,0x00,0x07,0xBB,0x72,0x70,0x08},
/*  COP3 IM Write +8 Bytes                               ,COE7,COE6,COE5,COE4,COE3,COE2,COE1,COE0 */
                                                    {0x84,0x01,0xAB,0xA2,0x38,0xAC,0x8B,0xA0,0x00},
                                                    {0x85,0x17,0x21,0x00,0x07,0xBB,0x72,0x70,0x08},
/*  COP4 IM Write +8 Bytes                               ,COE7,COE6,COE5,COE4,COE3,COE2,COE1,COE0 */
                                                    {0xC4,0x01,0xAB,0xA2,0x38,0xAC,0x8B,0xA0,0x00},
                                                    {0xC5,0x17,0x21,0x00,0x07,0xBB,0x72,0x70,0x08},
/*  COP1 FRX Write +8 Bytes                              ,COE7,COE6,COE5,COE4,COE3,COE2,COE1,COE0 */
                                                    {0x06,0x05,0x8F,0xF9,0x2F,0xE2,0xC2,0xB0,0x08},
/*  COP2 FRX Write +8 Bytes                              ,COE7,COE6,COE5,COE4,COE3,COE2,COE1,COE0 */
                                                    {0x46,0x05,0x8F,0xF9,0x2F,0xE2,0xC2,0xB0,0x08},
/*  COP3 FRX Write +8 Bytes                              ,COE7,COE6,COE5,COE4,COE3,COE2,COE1,COE0 */
                                                    {0x86,0x05,0x8F,0xF9,0x2F,0xE2,0xC2,0xB0,0x08},
/*  COP4 FRX Write +8 Bytes                              ,COE7,COE6,COE5,COE4,COE3,COE2,COE1,COE0 */
                                                    {0xc6,0x05,0x8F,0xF9,0x2F,0xE2,0xC2,0xB0,0x08},
/*  COP1 FRR Write +8 Bytes                              ,COE7,COE6,COE5,COE4,COE3,COE2,COE1,COE0 */
                                                    {0x07,0x07,0xAB,0xE2,0xA4,0x2A,0x9B,0xC0,0x08},
/*  COP2 FRR Write +8 Bytes                              ,COE7,COE6,COE5,COE4,COE3,COE2,COE1,COE0 */
                                                    {0x47,0x07,0xAB,0xE2,0xA4,0x2A,0x9B,0xC0,0x08},
/*  COP3 FRR Write +8 Bytes                              ,COE7,COE6,COE5,COE4,COE3,COE2,COE1,COE0 */
                                                    {0x87,0x07,0xAB,0xE2,0xA4,0x2A,0x9B,0xC0,0x08},
/*  COP4 FRR Write +8 Bytes                              ,COE7,COE6,COE5,COE4,COE3,COE2,COE1,COE0 */
                                                    {0xc7,0x07,0xAB,0xE2,0xA4,0x2A,0x9B,0xC0,0x08}};
/*  COP1 AX Write +4 Bytes                               ,COE3,COE2,COE1,COE0 */
_COEF4                                  COEF4    = {{0x08,0xC1,0x31,0xB2,0x46},
/*  COP2 AX Write +4 Bytes                               ,COE3,COE2,COE1,COE0 */
                                                    {0x48,0xC1,0x31,0xB2,0x46},
/*  COP3 AX Write +4 Bytes                               ,COE3,COE2,COE1,COE0 */
                                                    {0x88,0xC1,0x31,0xB2,0x46},
/*  COP4 AX Write +4 Bytes                               ,COE3,COE2,COE1,COE0 */
                                                    {0xc8,0xC1,0x31,0xB2,0x46},
/*  COP1 AR Write +4 Bytes                               ,COE3,COE2,COE1,COE0 */
                                                    {0x09,0xE6,0x7A,0xA2,0xB3},
/*  COP2 AR Write +4 Bytes                               ,COE3,COE2,COE1,COE0 */
                                                    {0x49,0xE6,0x7A,0xA2,0xB3},
/*  COP3 AR Write +4 Bytes                               ,COE3,COE2,COE1,COE0 */
                                                    {0x89,0xE6,0x7A,0xA2,0xB3},
/*  COP4 AR Write +4 Bytes                               ,COE3,COE2,COE1,COE0 */
                                                    {0xc9,0xE6,0x7A,0xA2,0xB3}};
/*==========================================================================*/
#endif /*#else #if 0*/
#endif /*#if !defined(QVOX1)*/

/*425 Hz*/
/*  COP1 TG1 Write +4 Bytes                          ,COE3,COE2,COE1,COE0 */
BYTE                                TG1_425[5]= {0x0c,0x0b,0xb6,0x39,0x33};
/*450 Hz*/
/*  COP1 TG2 Write +4 Bytes                          ,COE3,COE2,COE1,COE0 */
BYTE                                TG2_450[5]= {0x0d,0x0b,0x7a,0x09,0x50};

/*2130 Hz*/
/*  COP1 TG1 Write +4 Bytes                          ,COE3,COE2,COE1,COE0 */
BYTE                                TG1_2130[5]= {0x0c,0x82,0xC0,0x30,0x36};
/*2750 Hz*/
/*  COP1 TG2 Write +4 Bytes                          ,COE3,COE2,COE1,COE0 */
BYTE                                TG2_2750[5]= {0x0d,0x80,0x3C,0x30,0x20};

/*  COP1 TG1 Write +4 Bytes                               ,COE3,COE2,COE1,COE0 */
BYTE                                TG1_DTMF[4][5]= {{0x0c,0x0a,0x33,0x5a,0x2c}, /*697 Hz: 1,2,3,A*/
                                                     {0x0c,0x12,0x33,0x5a,0xc3}, /*770 Hz: 4,5,6,B*/
                                                     {0x0c,0x13,0x3c,0x5b,0x40}, /*852 Hz: 7,8,9,C*/
                                                     {0x0c,0x1d,0x30,0x5c,0xcc}};/*941 Hz: *,0,#,D*/

/*  COP1 TG2 Write +4 Bytes                                ,COE3,COE2,COE1,COE0 */
BYTE                                TG2_DTMF[4][5]= {{0x0d,0x32,0x40,0x52,0xb3}, /*1209 Hz: 1,4,7,**/
                                                     {0x0d,0xeb,0xa6,0x52,0x30}, /*1336 Hz: 2,5,8,0*/
                                                     {0x0d,0xaa,0xac,0x51,0xe0}, /*1477 Hz: 3,6,9,#*/
                                                     {0x0d,0x9b,0x50,0x51,0x25}};/*1633 Hz: A,B,C,D*/

/*  COP1 TG1 Write +4 Bytes                               ,COE3,COE2,COE1,COE0 */
//BYTE                                TG1_DTMF[4][5]= {{0x0c,0x0a,0x33,0x5a,0x2c}, /*697 Hz: 1,2,3,A*/
//                                                   {0x0c,0x12,0x33,0x5a,0xc3}, /*770 Hz: 4,5,6,B*/
//                                                   {0x0c,0x13,0x3c,0x5b,0x40}, /*852 Hz: 7,8,9,C*/
//                                                   {0x0c,0x1d,0x30,0x5c,0xcc}};/*941 Hz: *,0,#,D*/

/*  COP1 TG2 Write +4 Bytes                                ,COE3,COE2,COE1,COE0 */
//BYTE                                TG2_DTMF[4][5]= {{0x0d,0x32,0x40,0x52,0xb3}, /*1209 Hz: 1,4,7,**/
//                                                   {0x0d,0xeb,0xa6,0x52,0x30}, /*1336 Hz: 2,5,8,0*/
//                                                   {0x0d,0xaa,0xac,0x51,0xe0}, /*1477 Hz: 3,6,9,#*/
//                                                   {0x0d,0x9b,0x50,0x51,0x25}};/*1633 Hz: A,B,C,D*/
//
/*==========================================================================*/

#pragma data_seg()
