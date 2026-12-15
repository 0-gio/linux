#ifndef _CONVERT_KERNEL_
#define _CONVERT_KERNEL_


#pragma pack (2)
typedef struct _sevenzip_ {
    char            ID[6];
    char            Major_id;
    char            Minor_id;
    unsigned int    CRC;
    UInt64          NextHeaderOffset;
    UInt64          NextHeaderSize;
    unsigned int    NextHeaderCRC;
} sigHeader;
#pragma pack ()

enum PropertyID {
    
    k7zIdEnd,
    
    k7zIdHeader,
    
    k7zIdArchiveProperties,
    
    k7zIdAdditionalStreamsInfo,
    k7zIdMainStreamsInfo,
    k7zIdFilesInfo,
  
    k7zIdPackInfo,
    k7zIdUnPackInfo,
    k7zIdSubStreamsInfo,
  
    k7zIdSize,
    k7zIdCRC,
  
    k7zIdFolder,
  
    k7zIdCodersUnPackSize,
    k7zIdNumUnPackStream,
  
    k7zIdEmptyStream,
    k7zIdEmptyFile,
    k7zIdAnti,
  
    k7zIdName,
    k7zIdCreationTime,
    k7zIdLastAccessTime,
    k7zIdLastWriteTime,
    k7zIdWinAttributes,
    k7zIdComment,
  
    k7zIdEncodedHeader,
  
    k7zIdStartPos
};


typedef struct _CSzByteBuffer {    
	size_t Capacity;
  Byte *Items;
} CSzByteBuffer;

#define kMethodIDSize 15

typedef struct _CMethodID{
  Byte ID[kMethodIDSize];
  Byte IDSize;
} CMethodID;

typedef struct _CCoderInfo{
  UInt32 NumInStreams;
  UInt32 NumOutStreams;
  CMethodID MethodID;
  CSzByteBuffer Properties;
} CCoderInfo;

typedef struct _data_ {
    unsigned char *Data;
    unsigned int   Size;
} DATA;

struct lzma_header {
    unsigned int    magic_version;
    unsigned int    packed_len;
    unsigned int    unpacked_len;
    unsigned int    crc;
    unsigned char   properties[8];
};

#endif
