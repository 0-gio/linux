/**
 * Copyright (C) 2006-2014 Ikanos Communications.
 * 
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * version 2 as published by the Free Software Foundation. 
 *
 * Info:
 * Registers of CEN are defined
 * 
 */
#ifndef __CEN_H__
#define __CEN_H__


/* Registers of CEN are defined here */
/*-----------------------------------------------------------------------------*/
/* CEN Control Status Registers */
/* Control Registers to program for data transfer from DMEM -> CEN -- TxDMA */
#define     TX_CTRL_REG_Start_Tx                        0x0001  /* Bit  0   */
#define     TX_CTRL_REG_Start_Tx_BIT                    0   /* Bit  0   */
#define     TX_CTRL_REG_LD_NEW_CTRL                     0x0002  /* Bit  1   */
#define     TX_CTRL_REG_FIRST_BLOCK                     0x0004  /* Bit  2   */
#define     TX_CTRL_REG_LOAD_IV                         0x0008  /* Bit  3   */
#define     TX_CTRL_REG_ALGO_DES_TDES                   0x0000  /* Bits 5:4 */
#define     TX_CTRL_REG_ALGO_AES                        0x0010  /* Bits 5:4 */
#define     TX_CTRL_REG_ALGO_AUTH_NORMAL                0x0030  /* Bits 5:4 */ 
/* Simple Authentication Hash Algorithms:       MD5/SHA-1/SHA-256 */

#define     TX_CTRL_REG_ALGO_AUTH_HMAC                  0x0020  /* Bits 5:4 */ 
/* HMAC Authentication Hash with Algorithms:    MD5/SHA-1/SHA-256 */

#define     TX_CTRL_REG_MULTITASK_SINGLE                0x0000  /* Bits 8:6 */ /* No Pass */
#define     TX_CTRL_REG_MULTITASK_AUTH_FOLLOW_UP        0x0080  /* Bits 8:6 */ /* No Pass */
#define     TX_CTRL_REG_MULTITASK_FOLLOW_UP_AUTH_ENC    0x0040  /* Bits 8:6 */ /* Pipe Pass */
#define     TX_CTRL_REG_MULTITASK_FOLLOW_UP_AUTH_DEC    0x00c0  /* Bits 8:6 */ /* Parallel Pass */
#define     TX_CTRL_REG_MULTITASK_FRESH_AUTH_ENC        0x0140  /* Bits 8:6 */ /* Pipe Pass */
#define     TX_CTRL_REG_MULTITASK_FRESH_AUTH_DEC        0x01c0  /* Bits 8:6 */ /* Parallel Pass */
#define     TX_CTRL_REG_IR_FLAG                         0x0200  /* Bit  9   */
#define     TX_CTRL_REG_IR_FLAG_BIT                     9   /* Bit  9   */
#define     TX_CTRL_REG_Abort_Tx                        0x0400  /* Bit  10  */

#define         CEN_TX_CTRL_REG                         0x60
#define         CEN_TX_ADDR_REG                         0x61
#define         CEN_TX_LEN_REG                          0x62

/*-----------------------------------------------------------------------------*/

/* Control Registers to program for data transfer from CEN -> DMEM -- RxDMA */
#define     RX_CTRL_REG_Start_Rx                        0x0001 /* Bit   0   */
#define     RX_CTRL_REG_Start_Rx_BIT                    0   /* Bit  0   */
#define     RX_CTRL_REG_ENCR_ALGO_BIT                   1   /* Bit  1   */
#define     RX_CTRL_REG_Algorithm_DES_TDES              0x0000 /* Bit   1   */
#define     RX_CTRL_REG_Algorithm_AES                   0x0002 /* Bit   1   */
#define     RX_CTRL_REG_Abort_Rx                        0x0100 /* Bit   8   */

#define         CEN_RX_CTRL_REG                         0x64
#define         CEN_RX_ADDR_REG                         0x65
#define         CEN_RX_LEN_REG                          0x66

/*-----------------------------------------------------------------------------*/

/* CEN Encryption Control Registers */
#define     CEN_ENCR_CTRL_LO_REG_KEY_SIZE_128           0x0000 /* Bits  4:3  */
#define     CEN_ENCR_CTRL_LO_REG_KEY_SIZE_192           0x0008 /* Bits  4:3  */
#define     CEN_ENCR_CTRL_LO_REG_KEY_SIZE_256           0x0010 /* Bits  4:3  */
#define     CEN_ENCR_CTRL_LO_REG_POWER                  0x0020 /* Bit   5    */
#define     CEN_ENCR_CTRL_LO_REG_RESET                  0x0040 /* Bit   6    */
#define     CEN_ENCR_CTRL_LO_REG_ENCRYPT_ENCR           0x0080 /* Bit   7    */
#define     CEN_ENCR_CTRL_LO_REG_ENCRYPT_ENCR_BIT       7 /* Bit   7    */
#define     CEN_ENCR_CTRL_LO_REG_ENCRYPT_DECR           0x0000 /* Bit   7    */
#define     CEN_ENCR_CTRL_LO_REG_ALGO_ECB               0x0000 /* Bits  11:8 */
#define     CEN_ENCR_CTRL_LO_REG_ALGO_CBC               0x0100 /* Bits  11:8 */
#define     CEN_ENCR_CTRL_LO_REG_ALGO_CFB               0x0200 /* Bits  11:8 */
#define     CEN_ENCR_CTRL_LO_REG_ALGO_OFB               0x0300 /* Bits  11:8 */
#define     CEN_ENCR_CTRL_LO_REG_ALGO_TECB              0x0400 /* Bits  11:8 */
#define     CEN_ENCR_CTRL_LO_REG_ALGO_TCBC              0x0500 /* Bits  11:8 */
#define     CEN_ENCR_CTRL_LO_REG_ALGO_TCFB              0x0600 /* Bits  11:8 */
#define     CEN_ENCR_CTRL_LO_REG_ALGO_TOFB              0x0700 /* Bits  11:8 */
#define     CEN_ENCR_CTRL_LO_REG_ALGO_RECB              0x0800 /* Bits  11:8 */
#define     CEN_ENCR_CTRL_LO_REG_ALGO_RCBC              0x0900 /* Bits  11:8 */
#define     CEN_ENCR_CTRL_LO_REG_ALGO_RCFB              0x0a00 /* Bits  11:8 */
#define     CEN_ENCR_CTRL_LO_REG_ALGO_ROFB              0x0b00 /* Bits  11:8 */
#define     CEN_ENCR_CTRL_LO_REG_ALGO_RCBC_MAC          0x0c00 /* Bits  11:8 */
#define     CEN_ENCR_CTRL_LO_REG_ALGO_RCTR              0x0d00 /* Bits  11:8 */

#define         CEN_ENCR_CTRL_LO_REG                    0x70

/*-----------------------------------------------------------------------------*/

#define     CEN_ENCR_CTRL_HI_REG_LENGTH_MASK            0x007F /* Bits   6:0 */
#define     CEN_ENCR_CTRL_HI_REG_BLOCK_NUM_MASK         0x3F80 /* Bits  13:7 */
#define     CEN_ENCR_CTRL_HI_REG_VERIF_MODE             0x4000 /* Bit   14   */
#define     CEN_ENCR_CTRL_HI_REG_OR_EN                  0x8000 /* Bit   15   */

#define         CEN_ENCR_CTRL_HI_REG                    0x71

/*-----------------------------------------------------------------------------*/

#define     CEN_AUTH_CTRL_REG_POWER                     0x0020 /* Bit    5   */
#define     CEN_AUTH_CTRL_REG_RESET                     0x0040 /* Bit    6   */
#define     CEN_AUTH_CTRL_REG_ALGORITHM_MD5             0x0E00 /* Bits  11:8 */
#define     CEN_AUTH_CTRL_REG_ALGORITHM_SHA1            0x0F00 /* Bits  11:8 */
#define     CEN_AUTH_CTRL_REG_ALGORITHM_SHA256          0x0C00 /* Bits  11:8 */
#define     CEN_AUTH_CTRL_REG_ICV_ONLY                  0x1000 /* Bit   12   */
#define     CEN_AUTH_CTRL_REG_OR_EN                     0x8000 /* Bit   15   */
#define     CEN_AUTH_CTRL_REG_ALGO_MASK                 CEN_AUTH_CTRL_REG_ALGORITHM_SHA1

#define         CEN_AUTH_CTRL_REG                       0x72

/*-----------------------------------------------------------------------------*/

#define         CEN_HASH_REG                            0x74 //0x0074-0x0083
#define         CEN_HASH_REG_END                        0x83 //0x0074-0x0083

#define         CEN_KEY_CRYPTO_REG                      0x84 //0x0084-0x0093
#define         CEN_KEY_CRYPTO_REG_END                  0x93 //0x0084-0x0093

#define         CEN_IV_CRYPTO_REG                       0x94 //0x0094-0x009b
#define         CEN_IV_CRYPTO_REG_END                   0x9b //0x0094-0x009b

#define         CEN_NEXT_IV_CRYPTO_REG                  0x9c //0x009c-0x00a3
#define         CEN_NEXT_IV_CRYPTO_REG_END              0xa3 //0x009c-0x00a3

#define         CEN_KEY_HASH_REG                        0xa4 //0x00a4-0x00b3
#define         CEN_KEY_HASH_REG_END                    0xb3 //0x00a4-0x00b3

#define         CEN_IV_HASH_REG                         0xb4 //0x00b4-0x00c3
#define         CEN_IV_HASH_REG_END                     0xc3 //0x00b4-0x00c3

#define         CEN_MSGLEN_HASH_REG                     0xc4 //0x00c4-0x00c7
#define         CEN_MSGLEN_HASH_REG_END                 0xc7 //0x00c4-0x00c7

#define         CEN_IL_HASH_REG                         0xc8 //0x00c8-0x00cb
#define         CEN_IL_HASH_REG_END                     0xcb //0x00c8-0x00cb

#define         CEN_NEXT_IL_HASH_REG                    0xcc //0x00cc-0x00cf
#define         CEN_NEXT_IL_HASH_REG_END                0xcf //0x00cc-0x00cf

#define         CEN_IO_HASH_REG                         0xd0 //0x00d0-0x00df
#define         CEN_IO_HASH_REG_END                     0xdf //0x00d0-0x00df

/*-----------------------------------------------------------------------------*/

#define     CEN_HASH_REG_SIZE                           16 //half words, 2 bytes
#define     CEN_KEY_CRYPTO_REG_SIZE                     16 //half words, 2 bytes
#define     CEN_IV_CRYPTO_REG_SIZE                       8 //half words, 2 bytes
#define     CEN_NEXT_IV_CRYPTO_REG_SIZE                  8 //half words, 2 bytes
#define     CEN_KEY_HASH_REG_SIZE                       16 //half words, 2 bytes
#define     CEN_IV_HASH_REG_SIZE                        16 //half words, 2 bytes
#define     CEN_MSGLEN_HASH_REG_SIZE                     4 //half words, 2 bytes
#define     CEN_IL_HASH_REG_SIZE                         4 //half words, 2 bytes
#define     CEN_NEXT_IL_HASH_REG_SIZE                    4 //half words, 2 bytes
#define     CEN_IO_HASH_REG_SIZE                        16 //half words, 2 bytes

/*-----------------------------------------------------------------------------*/


#define     CRYPTO_CIPHER_DES_KEY_SIZE                  8    //  64-bit Key Size
#define     CRYPTO_CIPHER_TDES_KEY_SIZE                 24   // 192-bit Key Size
#define     CRYPTO_CIPHER_AES128_KEY_SIZE               16   // 128-bit Key Size 
#define     CRYPTO_CIPHER_AES192_KEY_SIZE               24   // 192-bit Key Size  
#define     CRYPTO_CIPHER_AES256_KEY_SIZE               32   // 256-bit Key Size
#define     CRYPTO_CIPHER_DES_TDES_IV_SIZE              8
#define     CRYPTO_CIPHER_AES_IV_SIZE                   16

#define     CRYPTO_AUTH_HMAC_MD5_KEY_SIZE               16    // 128-bit Key Size
#define     CRYPTO_AUTH_HMAC_SHA1_KEY_SIZE              20    // 160-bit Key Size 
#define     CRYPTO_AUTH_HMAC_SHA256_KEY_SIZE            32    // 256-bit Key Size
#define     CRYPTO_AUTH_HMAC_96_BIT_TRUNCATION          12
#define     CRYPTO_AUTH_HMAC_128_BIT_TRUNCATION		16

/*-----------------------------------------------------------------------------*/


/*
 *  Block Details:  Following are the details required per block to perform CRYPTO operation:
 *                 Data  -- Holds the data that needs to be DMA'ed into DDR, after CRYPTO operation, if need be
 *           Data Length -- Total length of data that is valid in 'Data'
 *         Crypto Offset -- Offset from where CRYPTO operation should start
 *  MAX Data block is calculated as Follows:
 *         CRYPTO BLOCK SIZE = compile time setting option, default to 128 bytes (borrowed from old code)
 *            L2 Header Size = Max L2 header that can be available is:
 *                           = ATM Hdr + Eth Hdr + VLAN Hdr + PPPoE Header + PPP Header
 *                           =  10     +  14     +  4       +   6          +   2
 *                           = 36 bytes
 *       Tunnel Header Size  = Max Tunnel header that can be added is:
 *                           = MAX IP Hdr + UDP Hdr + ESP Hdr  (IPV6 header is also considered in calculation)
 *                           =     40     +  8      + 24
 *                           = 72 bytes
 *
 *        Total Block Size = CRYPTO BLOCK SIZE + L2 Header Size + Tunnel Header Size
 *                         =           128     +     36         +  72
 *                         =    236 bytes
 *  Based on DMEM availability CRYPTO BLOCK SIZE can be conditionally increased or decreased.  This parameter MUST be multiple of word (4 bytes) 
 *  Offset must be pointing to DMEM Address which is word boundary, meaning least significant 2 bits is b'00 (binary notation, as per LSI notation)
 *
 * 
 */


#define     CRYPTO_BLOCK_SIZE       128
#define     MAX_L2_HDR_SIZE         36

#ifdef IPSEC_IPV6_SUPPORT
#define     MAX_L3_HDR_SIZE         40  // IPV6 header size 
#else
#define     MAX_L3_HDR_SIZE         20  // IPV4 header size 
#endif

#ifdef IPSEC_NAT_T_SUPPORT
#define     MAX_L4_HDR_SIZE         8
#else
#define     MAX_L4_HDR_SIZE         0
#endif

#define     ESP_SPI_FIELD_SIZE      4
#define     ESP_SN_FIELD_SIZE       4
#define     ESP_FIXED_HDR_SIZE      (ESP_SPI_FIELD_SIZE + ESP_SN_FIELD_SIZE)
#define     MAX_ESP_VAR_HDR_SIZE    16
#define     ESP_MAX_IV_SIZE         MAX_ESP_VAR_HDR_SIZE
#define     MAX_ESP_HDR_SIZE        (ESP_FIXED_HDR_SIZE + MAX_ESP_VAR_HDR_SIZE)   //24
#define     MAX_TUNNEL_HDR_SIZE     (MAX_L3_HDR_SIZE + MAX_ESP_HDR_SIZE + MAX_L4_HDR_SIZE)  //40+24+8 = 72 MAX 
#define     TOTAL_CRYPTO_BLOCK_SIZE (CRYPTO_BLOCK_SIZE + MAX_L2_HDR_SIZE + MAX_TUNNEL_HDR_SIZE)  // 128 + 36 + 72
#define     L2_AND_TUNNEL_HDR_LEN   (MAX_L2_HDR_SIZE + MAX_TUNNEL_HDR_SIZE)  //36+72 = 108
#define     IPSEC_ICV_LENGTH        12

#define     MAX_IP_AND_ESP_HDR_SIZE (MAX_L3_HDR_SIZE + MAX_ESP_HDR_SIZE)   //20(IPHdr)+8i(ESP fixed Hdr)+16(max IV len)

typedef struct cryptoBlock_s
{
    unsigned char ucaL2AndTunnelHdrBuf[L2_AND_TUNNEL_HDR_LEN]; // 108
    unsigned char ucaCryptoData[CRYPTO_BLOCK_SIZE];            //128
    unsigned short usCryptoDataLength;
    unsigned char ucCryptoOffset;   //offset should be calculated from l2AndTunnelHdrBuf[0] and not from cryptoData
}cryptoBlock_t;



typedef enum
{
    SECAP_ESP_TUNNEL_OUTGOING_FLOW=0,
    SECAP_ESP_TUNNEL_INCOMING_FLOW=2,
    SECAP_ESP_TRANSPORT_OUTGOING_FLOW=4,
    SECAP_ESP_TRANSPORT_INCOMING_FLOW=6,
    SECAP_L2TP_OUTGOING_FLOW=8,
    SECAP_L2TP_INCOMING_FLOW=10
}eSecapOperation_t;



typedef enum 
{
    CRYPTO_OPERATION_CIPHER_ONLY,    //ENCR or DECR
    CRYPTO_OPERATION_AUTH_ONLY,
    CRYPTO_OPERATION_FRESH_AUTH_AND_CIPHER,
    CRYPTO_OPERATION_FOLLOWUP_AUTH_AND_CIPHER,
}eCryptoOperation_t;

typedef enum
{
    CRYPTO_CIPHER_ALG_DES=1,
    CRYPTO_CIPHER_ALG_TDES,
    CRYPTO_CIPHER_ALG_AES128,
    CRYPTO_CIPHER_ALG_AES192,
    CRYPTO_CIPHER_ALG_AES256,
    CRYPTO_CIPHER_ALG_NONE
}eCryptoCipherAlg_t;

typedef enum
{
    CRYPTO_CIPHER_OPERATION_ENCR=1,
    CRYPTO_CIPHER_OPERATION_DECR,
    CRYPTO_CIPHER_OPERATION_NONE
}eCryptoCipherOperation_t;

typedef enum
{
    CRYPTO_CIPHER_BLOCK_MODE_ECB=1,
    CRYPTO_CIPHER_BLOCK_MODE_CBC,
    CRYPTO_CIPHER_BLOCK_MODE_CFB,
    CRYPTO_CIPHER_BLOCK_MODE_OFB,
    CRYPTO_CIPHER_BLOCK_MODE_CTR,        // only valid for AES
    CRYPTO_CIPHER_BLOCK_MODE_CBC_MAC,    // only valid for AES
    CRYPTO_CIPHER_BLOCK_MODE_NONE
}eCryptoCipherBlockMode_t;
typedef enum
{
    CRYPTO_AUTH_ALG_MD5=1,
    CRYPTO_AUTH_ALG_SHA1,
    CRYPTO_AUTH_ALG_SHA256,
    CRYPTO_AUTH_ALG_HMAC_MD5,
    CRYPTO_AUTH_ALG_HMAC_SHA1,
    CRYPTO_AUTH_ALG_HMAC_SHA256,
    CRYPTO_AUTH_ALG_NONE

}eCryptoAuthAlg_t;

typedef enum
{
    CEN_CONFIG_BLOCK_FIRST = 0,
    CEN_CONFIG_BLOCK_NEXT,
    CEN_CONFIG_BLOCK_LAST,
    CEN_CONFIG_BLOCK_FIRST_ONLY
}eCryptoBlockType_t;


typedef struct cryptoOperation_s
{
#define CRYPTO_OPERATION_DONE   1
    unsigned char ucIcvFullLength; // 1 byte
    unsigned char ucIcvTruncLength; // 1 byte
    unsigned short usCryptoOperationDone; // 1 byte
    unsigned char  eCryptoOp;        // 1 byte
    unsigned char  eSecapOp;        // 1 byte
    unsigned int uiDataSrc;  //DDR address from where Data block is available - 4 bytes
    unsigned int uiDataDst;  //DDR address to store Data block after CRYPTO operation - 4 bytes
    unsigned short usDataLength; // 4 bytes
    unsigned short usTxCtrlReg;
    unsigned short usTxCtrlRegFirstBlock;
    unsigned short usTxCtrlRegLastBlock;
    unsigned short usTxCtrlRegAuthOnlyBlock;
    unsigned short usRxCtrlReg;
    unsigned short usCenEncrCtrlLo; //2
    unsigned short usCenEncrCtrlHi; //2
    unsigned short usCenAuthCtrl;   //2
    unsigned short usaCenKeyCrypto[CEN_KEY_CRYPTO_REG_SIZE]; // 16 * 2  = 32
    unsigned short usaCenIvCrypto[CEN_IV_CRYPTO_REG_SIZE];   //  8 * 2  = 16
    unsigned short usaCenKeyHash[CEN_KEY_HASH_REG_SIZE];     // 16 * 2  = 32
    unsigned short usaCenMsgLenHash[CEN_MSGLEN_HASH_REG_SIZE];// 4 * 2  =  8
    unsigned short usAuthOnlyLength;   // 2 bytes
    unsigned char ucIvLength;
    unsigned short usaCenHash[CEN_HASH_REG_SIZE];                      // 2 * 16 = 32

}cryptoOperation_t;




#endif  /* __CEN_H__ */



