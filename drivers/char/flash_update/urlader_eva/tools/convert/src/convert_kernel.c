/*-------------------------------------------------------------------------------------*\

    $Header$

    $Id$

    $Log$

\*-------------------------------------------------------------------------------------*/
#include <stdio.h>
#include <stdlib.h>

#include <malloc.h>

#include <sys/types.h>
#include <sys/stat.h>

#include "7zTypes.h"
#include "memory.h"
#include "convert_kernel.h"

#include "crc32-8.h"


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
SZ_RESULT SzReadByte(DATA *sd, Byte *b) {
    
    if (sd->Size == 0)
        return SZE_ARCHIVE_ERROR;
    sd->Size--;
    *b = *sd->Data++;
    return SZ_OK;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
SZ_RESULT SzReadBytes(DATA *sd, Byte *data, size_t size){

    size_t i;
    for (i = 0; i < size; i++) {
        RINOK(SzReadByte(sd, data + i));
    }
    return SZ_OK;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
SZ_RESULT SzReadNumber(DATA *sd, UInt64 *value) {

    Byte firstByte;
    Byte mask = 0x80;
    int i;

    RINOK(SzReadByte(sd, &firstByte));
    *value = 0;

    for (i = 0; i < 8; i++) {
        Byte b; 
        if ((firstByte & mask) == 0) {
            UInt64 highPart = firstByte & (mask - 1);
            *value += (highPart << (8 * i));
            return SZ_OK;
        }
        RINOK(SzReadByte(sd, &b));
        *value |= ((UInt64)b << (8 * i));
        mask >>= 1;
    }
    return SZ_OK;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
SZ_RESULT SzReadNumber32(DATA *sd, UInt32 *value) {

    UInt64 value64;
    RINOK(SzReadNumber(sd, &value64));
    if (value64 >= 0x80000000)
        return SZE_NOTIMPL;
    if (value64 >= ((UInt64)(1) << ((sizeof(size_t) - 1) * 8 + 2)))
        return SZE_NOTIMPL;
    *value = (UInt32)value64;
        return SZ_OK;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
SZ_RESULT SzSkeepData(DATA *sd) {
    UInt64 size;

    RINOK(SzReadNumber(sd, &size));
    if (size > sd->Size)
        return SZE_ARCHIVE_ERROR;
    sd->Size -= (size_t)size;
    sd->Data += (size_t)size;
    return SZ_OK;
}
    
SZ_RESULT SzReadArchiveProperties(DATA *sd) {

    while(1)  {
        UInt64 type;
        RINOK(SzReadNumber(sd, &type));
        if (type == k7zIdEnd)
            break;
        SzSkeepData(sd);
    }
    return SZ_OK;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
SZ_RESULT SzReadSize(DATA *sd, CFileSize *value) {

    UInt64 value64;

    RINOK(SzReadNumber(sd, &value64));
    *value = (CFileSize)value64;
    return SZ_OK;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
SZ_RESULT SzSkeepDataSize(DATA *sd, UInt64 size) {

    if (size > sd->Size)
        return SZE_ARCHIVE_ERROR;
    sd->Size -= (size_t)size;
    sd->Data += (size_t)size;
    return SZ_OK;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
SZ_RESULT SzWaitAttribute(DATA *sd, UInt64 attribute) {

    while(1) {
        UInt64 type;
        RINOK(SzReadNumber(sd, &type));
        if (type == attribute)
            return SZ_OK;
        if (type == k7zIdEnd)
            return SZE_ARCHIVE_ERROR;
        RINOK(SzSkeepData(sd));
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
SZ_RESULT SzReadPackInfo(DATA *sd, struct lzma_header *header) {
  
    UInt32      numPackStreams;
    CFileSize   dataOffset, packed_size;

    RINOK(SzReadSize(sd, &dataOffset));
    RINOK(SzReadNumber32(sd, &numPackStreams));

    if (numPackStreams != 1)    /* wir unterstützen keine Archive mit mehr als einem File */
        return SZE_ARCHIVE_ERROR;

    RINOK(SzWaitAttribute(sd, k7zIdSize));

    RINOK(SzReadSize(sd, &packed_size));
#ifdef _DEBUG
    printf("read packed_size %d\n", packed_size);
#endif

    header->packed_len = (unsigned int)packed_size;

    while(1) {
        UInt64 type;

        RINOK(SzReadNumber(sd, &type));
        if (type == k7zIdEnd)
            break;
        if (type == k7zIdCRC) { /* hier scheint normalerweise keine CRC- Summer zu stehen */
            fprintf(stderr, "[ReadPackInfo] nicht unterstütztes Archiv\n");
            return SZE_ARCHIVE_ERROR;
        }

        RINOK(SzSkeepData(sd));
    }
    
    return SZ_OK;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
SZ_RESULT SzReadSwitch(DATA *sd) {

  Byte external;
  RINOK(SzReadByte(sd, &external));
  return (external == 0) ? SZ_OK: SZE_ARCHIVE_ERROR;

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
SZ_RESULT SzGetNextFolderItem(DATA *sd, struct lzma_header *header) {

    UInt32      numCoders;
    UInt32      numBindPairs;
    UInt32      numPackedStreams;
    UInt32      i;
    UInt32      numInStreams = 0;
    UInt32      numOutStreams = 0;
    CCoderInfo  coder;
    Byte        mainByte;
    
    RINOK(SzReadNumber32(sd, &numCoders));
    if (numCoders != 1) {
        fprintf(stderr, "[ReadFolderInfo] mehr als 1 Folder wird z.Z. nicht unterstützt\n");
        return SZE_ARCHIVE_ERROR;
    }

    RINOK(SzReadByte(sd, &mainByte));
    coder.MethodID.IDSize = (Byte)(mainByte & 0xF);
    RINOK(SzReadBytes(sd, coder.MethodID.ID, coder.MethodID.IDSize));

    if ((coder.MethodID.ID[0] != 3) &&
        (coder.MethodID.ID[1] != 1) &&
        (coder.MethodID.ID[2] != 1)) {
            fprintf(stderr, "[ReadFolderInfo] die Komprimierungsmethode %d %d %d wird nicht unterstützt\n",
            coder.MethodID.ID[0],coder.MethodID.ID[1],coder.MethodID.ID[2]    );
            return SZE_ARCHIVE_ERROR;
    }

    if ((mainByte & 0x10) != 0) {
        RINOK(SzReadNumber32(sd, &coder.NumInStreams));
        RINOK(SzReadNumber32(sd, &coder.NumOutStreams));
    } else {
        coder.NumInStreams = 1;
        coder.NumOutStreams = 1;
    }
    if ((mainByte & 0x20) != 0) {
        UInt64 propertiesSize = 0;
        RINOK(SzReadNumber(sd, &propertiesSize));
        if (propertiesSize > 5) {
            fprintf(stderr, "[ReadFolderInfo] PropertiesSize > 5 wird z.Z. nicht unterstützt\n");
            return SZE_ARCHIVE_ERROR;
        }
        RINOK(SzReadBytes(sd, header->properties, (size_t)propertiesSize));
    }

    while ((mainByte & 0x80) != 0) {
        RINOK(SzReadByte(sd, &mainByte));
        RINOK(SzSkeepDataSize(sd, (mainByte & 0xF)));
        if ((mainByte & 0x10) != 0) {
            UInt32 n;
            RINOK(SzReadNumber32(sd, &n));
            RINOK(SzReadNumber32(sd, &n));
        }
        if ((mainByte & 0x20) != 0) {
            UInt64 propertiesSize = 0;
            RINOK(SzReadNumber(sd, &propertiesSize));
            RINOK(SzSkeepDataSize(sd, propertiesSize));
        }
    }
    numInStreams += (UInt32)coder.NumInStreams;
    numOutStreams += (UInt32)coder.NumOutStreams;
    
    numBindPairs = numOutStreams - 1;

    for (i = 0; i < numBindPairs; i++) {
        UInt32 tmp;
        RINOK(SzReadNumber32(sd, &tmp));        /* daten verwerfen */
        RINOK(SzReadNumber32(sd, &tmp));        /* daten verwerfen */
    }

    numPackedStreams = numInStreams - (UInt32)numBindPairs;

    if (numPackedStreams != 1) {
        for(i = 0; i < numPackedStreams; i++) {
            UInt32 tmp;     
            RINOK(SzReadNumber32(sd, &tmp));     /* daten verwerfen */
        }
    }
    return SZ_OK;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
SZ_RESULT SzReadUnPackInfo(DATA *sd, struct lzma_header *header) {

    UInt32      numFolders;
    CFileSize   unpacked_size;

    RINOK(SzWaitAttribute(sd, k7zIdFolder));
    RINOK(SzReadNumber32(sd, &numFolders));
    
    if (SzReadSwitch(sd) != SZ_OK) {
        fprintf(stderr, "[ReadUnPackInfo] ReadSwitch returned Error\n");
        return SZE_ARCHIVE_ERROR;
    }

    if (numFolders != 1) {
        fprintf(stderr, "[ReadUnPackInfo] mehr als 1 Folder wird z.Z. nicht unterstützt\n");
        return SZE_ARCHIVE_ERROR;
    }

    RINOK(SzGetNextFolderItem(sd, header));  /* get folder- infos */

    RINOK(SzWaitAttribute(sd, k7zIdCodersUnPackSize));

    RINOK(SzReadSize(sd, &unpacked_size));
#ifdef _DEBUG
    printf("read unpacked_size %d\n", unpacked_size);
#endif

    header->unpacked_len = (unsigned int)unpacked_size;

    while(1) {
        UInt64 type;
        RINOK(SzReadNumber(sd, &type));
        if (type == k7zIdEnd)
            return SZ_OK;
        if (type == k7zIdCRC) {
            fprintf(stderr, "[ReadPackInfo] nicht unterstütztes Archiv\n");
            return SZE_ARCHIVE_ERROR;
        }
    }
    RINOK(SzSkeepData(sd));

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
SZ_RESULT SzReadStreamsInfo(DATA *sd, struct lzma_header *header) {

    UInt64 type;
    
    while(1) {
        RINOK(SzReadNumber(sd, &type));
        switch(type) {
            case k7zIdEnd:
                return SZ_OK;
            case k7zIdPackInfo:
                RINOK(SzReadPackInfo(sd, header));
                break;
            case k7zIdUnPackInfo:
                RINOK(SzReadUnPackInfo(sd, header));
                break;
            case k7zIdSubStreamsInfo:
                /* substream Infos sind für uns nicht relevant */
//                RINOK(SzReadSubStreamsInfo(sd, header));  
                return SZ_OK;
                break;
            default:
                return SZE_FAIL;
        }
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
SZ_RESULT SzReadHeader(DATA *sd, struct lzma_header *header) {

    UInt64 type;

    RINOK(SzReadNumber(sd, &type));

    if (type == k7zIdArchiveProperties) {
        /* skip data */
        RINOK(SzReadArchiveProperties(sd));
        RINOK(SzReadNumber(sd, &type));
    }
 
    if (type == k7zIdMainStreamsInfo) {        /* read streaminfo */
        RINOK(SzReadStreamsInfo(sd, header));
        RINOK(SzReadNumber(sd, &type));
    } else {
        return SZE_NOTIMPL;
    }

    return SZ_OK;

}

/*------------------------------------------------------------------------------------------*\
 *
\*------------------------------------------------------------------------------------------*/
unsigned char SignatureID[6] = { '7', 'z', 0xbc, 0xaf, 0x27, 0x1c };
#define HEADER_MAJOR_ID 0
#define HEADER_MINOR_ID 2

#define MAGIC_VERSION   0x075A0201

unsigned int set_lzma_header( FILE *in, sigHeader *SignatureHeader, struct lzma_header *header) {

    DATA            data;
    unsigned char   *buffer;
    unsigned int    NextHeaderSize;
    unsigned int    NextHeaderOffset;
    UInt64          type;

    fread(SignatureHeader, sizeof(char), sizeof(sigHeader), in);
    if ((!memcmp(SignatureHeader->ID, SignatureID, 6)) && 
        (SignatureHeader->Major_id == HEADER_MAJOR_ID) && 
        (SignatureHeader->Minor_id == HEADER_MINOR_ID)) {
#ifdef _DEBUG
        printf("SignatureHeader OK\n");
        printf("NextHeaderOffset %d NextHeaderSize %d\n", (unsigned int)SignatureHeader->NextHeaderOffset, (unsigned int)SignatureHeader->NextHeaderSize);
#endif
        NextHeaderSize = (unsigned int)SignatureHeader->NextHeaderSize;
        NextHeaderOffset = (unsigned int)SignatureHeader->NextHeaderOffset;
        fseek(in, NextHeaderOffset, SEEK_CUR); /* set filepointer to first Header */

        data.Data = buffer = (unsigned char *)malloc(NextHeaderSize);
        memset(data.Data, 0xff, NextHeaderSize);
        data.Size  = NextHeaderSize;
        if (data.Data) {
            /* einlesen des Headers */
            if (fread(data.Data, sizeof(char), NextHeaderSize, in) == NextHeaderSize) {
                RINOK(SzReadNumber(&data, &type));
                if (type == k7zIdHeader) {
                    RINOK(SzReadHeader(&data, header));
                    header->magic_version = MAGIC_VERSION;

                    free(buffer);
                    return SZ_OK;
                } 
                printf("dieser Header wird nicht unterstützt\n");
            }
        }
    }

    return SZE_DATA_ERROR;
}

/*------------------------------------------------------------------------------------------*\
 *
\*------------------------------------------------------------------------------------------*/
int main(int argc, char *argv[]) {

    FILE *in, *out;
    char *input_file    = NULL;
    char *output_file   = NULL;

    unsigned char       *buffer;
    int                 i, silent = 0;
    struct stat         file_info;
    struct lzma_header  hdr;
    sigHeader           SignatureHeader;

    for( i = 1 ; i < argc ; i++) {
        if(argv[i][0] == '-') {
            switch(argv[i][1]) {
                case 'i': /*--- input file ---*/
                    input_file = argv[++i];
                    break;
                case 'o': /*--- output file ---*/
                    output_file = argv[++i];
                    break;
                case 's':
                    silent = 1;
            }
        }
    }

    if (!silent)
        printf("[%s]: input %s output %s\n", argv[0], input_file, output_file);

    in = fopen(input_file, "rb");
    if(in == NULL) {
        fprintf(stderr, "[%s]: cant open input file %s\n", argv[0], input_file);
        return 2;
    }

    out = fopen(output_file, "wb");
    if(out == NULL) {
        fclose(in);
        fprintf(stderr, "[%s]: cant open output file %s\n", argv[0], output_file);
        return 3;
    }

    if (stat(input_file, &file_info)) {
        fclose(in);
        fclose(out);
        fprintf(stderr, "[%s] can not stat\n", input_file);
        return 4;
    }

    memset(&hdr, 0, sizeof(struct lzma_header));
    init_crc32();

    if (set_lzma_header(in, &SignatureHeader, &hdr) != SZ_OK) {
        fclose(in);
        fclose(out);
        return 5;
    }

    /*--- den filepointer auf den Anfang des Files setzen ---*/
    fseek(in, sizeof(sigHeader), SEEK_SET);

    buffer = (unsigned char *)malloc(hdr.packed_len);
    if (buffer) {
        if (fread(buffer, sizeof(char), hdr.packed_len, in) == hdr.packed_len) {
            hdr.crc = crc32_check(buffer, buffer + hdr.packed_len);

            if (!silent)
                printf("crc %x packed_len %d unpacked_len %d\n", hdr.crc, hdr.packed_len, hdr.unpacked_len);

            /*--- schreiben der Header- Infos ---*/
            fwrite((unsigned char *)&hdr, sizeof(char), sizeof(struct lzma_header), out);
            
            /*--- nun der Rest ---*/
            fwrite(buffer, sizeof(char), hdr.packed_len, out);

        }
    }

    fclose(in);
    fclose(out);
    return 0;
}
