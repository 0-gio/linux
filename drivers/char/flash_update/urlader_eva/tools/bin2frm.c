/*--------------------------------------------------------------------------------*\

    $Id: bin2frm.c 1.9 2005/02/07 13:42:21Z mbahr Exp $

    $Log: bin2frm.c $
    Revision 1.9  2005/02/07 13:42:21Z  mbahr
    FRITZ!CardExpress-Support (anderes MagicWord, Major/Minor gesetzt)
    Revision 1.6  2002/05/29 13:34:49Z  strevisany
    - Anpassung an Blackfin / Append erweitert
    Revision 1.5  2001/10/16 14:04:06Z  mbahr
    mbahr: Patch fuer Original-XbitBitfile
    Revision 1.4  2001/10/04 08:59:17Z  mbahr
    Revision 1.3  2001/09/25 12:38:36Z  mbahr
    mbahr: Fix: tempfile auch loeschen!
    Revision 1.2  2001/09/06 11:54:59Z  mbahr
    mbahr: warning free bei W4
    Revision 1.1  2001/09/06 11:34:55Z  mbahr
    Initial revision

\*--------------------------------------------------------------------------------*/

#if defined __LINUX__
#define __cdecl
#include <ctype.h>
#endif/*--- #if defined __LINUX__ ---*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define __far
#define __packed
#include "usb_prot.h"
#define FALSE   0
#define TRUE    1

#define VERSION "1.4"

#if defined __LINUX__
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
char *_tempnam(char *path, char *name){
    return name;
}
#endif/*--- #if defined __LINUX__ ---*/

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned int AddBytesOfDWord(unsigned int Value);
unsigned int ScanNumber(char *Nmb);
unsigned int CheckParam(unsigned char *s);

unsigned int Create_UBIKLodFile(char *Infile, char *Outfile, 
                                unsigned int MaxFirmwareSize, unsigned  int  EepromSize, 
                                unsigned int LoadAddr, unsigned int EntryAddr);

unsigned int Create_UpdateFile(char *Infile, char *Outfile, unsigned int LoadAddr, unsigned int EntryAddr, unsigned int AppendFlag);
unsigned int Create_USBFramefile(char *Infile, char *Outfile, unsigned int AppendFlag);
unsigned int Create_XILINX_UpdateFile(char *Infile, char *Outfile);
unsigned int XBitter(FILE *fi, FILE *fo);
unsigned int gFirmwareKennung = FIRMWARE_KENNUNG;

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned int AddBytesOfDWord(unsigned int Value) {
    unsigned int Sum;

    Sum  = (Value >> 0) & 0xFF;
    Sum += (Value >> 8) & 0xFF;
    Sum += (Value >> 16) & 0xFF;
    Sum += (Value >> 24) & 0xFF;

    return Sum;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned int ScanNumber(char *Nmb) {
    unsigned int HexLen,Zahl = 0, i = 0;

    if(*Nmb == '0' && toupper(*(Nmb + 1)) == 'X') {
        Nmb += 2;
    } else if(*Nmb == '$'){
        Nmb += 1;
    } else {
        return atoi(Nmb);     
    }

    HexLen = strlen(Nmb);
    while(HexLen--){
        Zahl <<= 4;
        if(Nmb[i] >= '0' && Nmb[i] <= '9') {
            Zahl |= (unsigned char)(Nmb[i] - (unsigned char)'0');
        } else if(Nmb[i] >= 'A' && Nmb[i] <= 'F') {
            Zahl |= (unsigned char)(Nmb[i] - (unsigned char)'A' + 10);
        } else if(Nmb[i] >= 'a' && Nmb[i] <= 'f') {
            Zahl |= (unsigned char)(Nmb[i] - (unsigned char)'a' + 10);
        }
    
        i++;
    }
    return Zahl;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned int CheckParam(unsigned char *s) {
    int Cmd;
    unsigned int retcode = FALSE;

    if(strlen((char *)s) >= 2) {
        if(s[0] == '-' || s[0] == '+') {
            Cmd = toupper( (int)s[1] ); 
            switch(Cmd) {
                /*-----------------------------------------------------------------------------*\
                    hier die gültigen Flags eintragen - Typen:
                                            A: (+/-Flag 
                                            B: (+/-Flag<Value>
                \*-----------------------------------------------------------------------------*/
                case 'I':
                case 'O':
                case 'A':
                case 'P':
                case 'X':
                case 'S':
                case 'L':
                case 'E':
                case 'K':
                   retcode = TRUE;
                   break;
                case 'F':
                   if(!strcmp((char *)&s[2], "ubik")) {
                       retcode = TRUE;
                   } else if(!strcmp((char *)&s[2], "frm")) {
                       retcode = TRUE;
                   } else {
                       retcode = FALSE;
                   }
                   break;  
            }
        } 
    }
    return retcode;
}

#define UBIK_FILE   1
#define USB_FILE    2
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int main(int argc, char *argv[]) {
    int switcher,Cmd;
    unsigned int argcount = 0, RetVal = 0;
    unsigned char *str;
    char Infile[80];
    char Outfile[80];
    unsigned int AppendFlag = 0;
    unsigned int XILINXFlag = FALSE;
    unsigned int LoadAddr       = 0;
    unsigned int EntryAddr      = 0;
    unsigned int FormatFile     = 0;
    unsigned int MaxFirmwareSize= (unsigned int)(-1);
    unsigned int EepromSize     = 0;

    Infile[0]  = '\0';
    Outfile[0] = '\0';

    printf("-- AVM (2001 - 2005) ---------------------- %s ---",VERSION);
    printf("\nConvert Bin-File/XILINX-File to USB-Framefile or Ubik-Loadfile\n"); 
    
    if(argc < 4) {
        fprintf(stderr, "\nUse: %s -i<infile> -o<outfile> +f<format> [+x] ...\n", argv[0]);
        fprintf(stderr, "\nParameter:");
        fprintf(stderr, "\n          +x: inputfile is a Xilinx-File (instead Bincode-File)");
        fprintf(stderr, "\n          +f: ubik - create UBIK-Lodfile (download over seriell or i2c)");
        fprintf(stderr, "\n              frm  - create Firmware-Framefile (download over USB-driver) ");
        fprintf(stderr, "\n          -l<loader_adr> (ignored  if inputfile a xilinxfile)");
        fprintf(stderr, "\n          -e<entrypoint> (ignored  if inputfile a xilinxfile)");
        fprintf(stderr, "\nSpecial Parameter for UBIK-Lodfile:");       
        fprintf(stderr, "\n          -p<eepromsize>  append '0xFF'-bytes to make eepromsize");
        fprintf(stderr, "\n          -s<maxfirmwaresize> maximum size of firmware !");
        fprintf(stderr, "\nSpecial Parameter for Firmware-Framefile:");       
        fprintf(stderr, "\n          +a[n]: Build to prepare for appending following framefiles");
        fprintf(stderr, "\n                 If n != 0 then ((n*3) - ((blocks %% 3) ? (blocks %% 3) : 3))");
        fprintf(stderr, "\n                 additional blocks will be appended");
        fprintf(stderr, "\n          +k<magic>:   replace Frm-Magicword");
        fprintf(stderr, "\n----------------------------------------------------\n");
        return 1; 
    }
    Infile[0]  = '\0';
    Outfile[0] = '\0';
    while(argc-- > 1) {
        argcount++;
        str = (unsigned char *)argv[argcount];
        if(CheckParam(str) == FALSE) {
            fprintf(stderr, "\n Failure in the Inputline: %s\n",str);
            return 1;
        }

        switcher = (int)str[0];
        Cmd      = toupper((int)str[1]);

        switch(Cmd) {
            case 'I':
               strcpy(Infile, (char *)&str[2]);
               break;  
            case 'O':
               strcpy(Outfile, (char *)&str[2]);
               break;  
            case 'A':
                if(switcher == '+') {
                    AppendFlag = 1 + ScanNumber((char *)&str[2]);
                }    
                break;    
            case 'K':
                gFirmwareKennung = ScanNumber((char *)&str[2]);
                /*--- printf("\nnew Firmware-magicword: %x", gFirmwareKennung); ---*/
                break;
            case 'X':
                if(switcher == '+') {
                    XILINXFlag = TRUE;
                }
                break;    
            case 'L':
                LoadAddr =  ScanNumber((char *)&str[2]); 
                break;             
            case 'E':
               EntryAddr =  ScanNumber((char *)&str[2]); 
               break;  
            case 'S':
                MaxFirmwareSize =  ScanNumber((char *)&str[2]); 
                break;             
            case 'P':
                EepromSize =  ScanNumber((char *)&str[2]); 
                break;             
            case 'F':
                if(!strcmp((char *)&str[2], "ubik")) {
                    FormatFile = UBIK_FILE;
                } else if(!strcmp((char *)&str[2], "frm")) {
                    FormatFile = USB_FILE;
                }
                break;             
        }
    }

    if(!strlen(Infile)) {
        fprintf(stderr, "\nNeed Infile! Use +i<filename>\n");
        return -1;
    }
    if(!strlen(Outfile)) {
        fprintf(stderr, "\nNeed Outfile! Use: -o<filename>\n");
        return -1;
    }
    if(!(FormatFile == USB_FILE || FormatFile == UBIK_FILE)) {
        fprintf(stderr, "\nMandatory parameter -f! Use: -ffrm or -fubik \n");
        return -1;
    }

    if(FormatFile == UBIK_FILE) {
        if(XILINXFlag) {
            fprintf(stderr, "\nUseless to create UBIK-Lodfile from Xilinx-File!\n");
            return -1;
        }    

        if(AppendFlag) {
            fprintf(stderr, "\nSetting +a: ignore for UBIK-Lodfile!\n");
        }

        RetVal = Create_UBIKLodFile(Infile, Outfile, MaxFirmwareSize, EepromSize, LoadAddr, EntryAddr);
    } else {
        char *tempfile  = _tempnam(".", "~BIN2FRM_TMPFILE_"); 
         
        if(!tempfile) {
            fprintf(stderr, "\nCannot create TempFile!\n");
            return -1;
        }

        if(MaxFirmwareSize != (unsigned int)(-1)) {
            fprintf(stderr, "\nSetting +s0x%x: ignore for Firmware-Framefile!\n",MaxFirmwareSize );
        }

        if(EepromSize != 0) {
            fprintf(stderr, "\nSetting +p0x%x: ignore for Firmware-Framefile!\n",EepromSize);
        }

        if(XILINXFlag) {
            if(LoadAddr) {
                fprintf(stderr, "\nSetting +l0x%x: ignore for XILINX-Updatefile!\n",LoadAddr );
            }

            if(EntryAddr != 0) {
                fprintf(stderr, "\nSetting +e0x%x: ignore for XILINX-Updatefile!\n",EntryAddr );
            }

            RetVal = Create_XILINX_UpdateFile(Infile, tempfile);
        } else {
            RetVal = Create_UpdateFile(Infile, tempfile, LoadAddr, EntryAddr, AppendFlag);

        }
        if(!RetVal) {
            RetVal = Create_USBFramefile(tempfile, Outfile, AppendFlag);
        }
        remove(tempfile);
        free(tempfile);
    }
    printf("\n----------------------------------------------------\n");
    return RetVal;
}

/*-------------------------------------------------------------------------------------*\
  fuer UBIK-Lodfile
\*-------------------------------------------------------------------------------------*/
struct _header {
    #define UBIK_KENNUNG    0xA2348765 
    unsigned int Firmware_Kennung;     /*--- 0xA2348765 ---*/
    unsigned int Firmware_Sum;         /*--- Summe aller Bytes excl Kennung und Summe ---*/
    unsigned int Firmware_EntryPoint;  /*--- Aufrufadresse - bei Boot-Code Adress Mapping ---*/
    unsigned int Firmware_LoadAddr;    /*--- Adresse im Internen RAM ---*/
    unsigned int Firmware_Length;      /*--- Anzahl der firmware-Bytes %4 == 0 ---*/
};
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned int Create_UBIKLodFile(char *Infile, char *Outfile, 
                                unsigned int MaxFirmwareSize, unsigned  int  EepromSize, 
                                unsigned int LoadAddr, unsigned int EntryAddr){
    struct _header Header;
    int AppendBytes = 0;
    unsigned int InFileLen, i, *Out; 
    FILE *fi;
    FILE *fo;
    printf("\nCreate UBIK-Lodfile for seriell or i2c!");

    fi = fopen(Infile,"rb");
    if(!fi) {
        fprintf(stderr, "\nCan't load inputfile: '%s'\n", Infile);
        return (unsigned int)-1;
    } 

    fo = fopen(Outfile,"wb");
    if(!fo) {
        fclose(fi);
        fprintf(stderr, "\nCan't write outputfile: '%s'\n", Outfile);
        return (unsigned int)-1;
    } 

    Header.Firmware_EntryPoint = EntryAddr;
    Header.Firmware_LoadAddr   = LoadAddr;

    /*--- Länge des Infiles ---*/
    fseek(fi,0,SEEK_END); 
    InFileLen = ftell(fi);
    fseek(fi,0,SEEK_SET); 
    
    if(InFileLen & 0x3) {
        fclose(fi);
        fclose(fo);
        fprintf(stderr, "\ninvalid binary file\n");
        return (unsigned int)-1;
    }

    if(InFileLen > MaxFirmwareSize ) {
        fclose(fi);
        fclose(fo);
        fprintf(stderr, "\nSize of Firmware(0x%x) greater allowed Firmwaresize(0x%x) !\n", InFileLen, MaxFirmwareSize );
        return (unsigned int)-1;
    }
 
    if(EepromSize) {
        AppendBytes = EepromSize - (InFileLen + sizeof(Header)); 
        if(AppendBytes < 0) {
            fclose(fi);
            fclose(fo);
            fprintf(stderr, "\nSize of Firmware (include Header)(0x%x) greater Eepromsize(0x%x)!\n", InFileLen + (unsigned int)sizeof(Header) , EepromSize);
            return (unsigned int)-1;
        }
        printf("\n(Append %d Bytes for eepromsize)", AppendBytes); 
    }

    Out = (unsigned int *)malloc(InFileLen + AppendBytes);
    if(!Out) {
        fclose(fi);
        fclose(fo);
        fprintf(stderr, "\nCan't reserve enough memory\n");
        return (unsigned int)-1;
    }
    memset(Out, 0xFF, InFileLen + AppendBytes);

    Header.Firmware_Length = InFileLen;
    InFileLen = InFileLen / (sizeof(unsigned int)); 
    fread(Out, sizeof(unsigned int), InFileLen, fi); 

    Header.Firmware_Sum  = AddBytesOfDWord(Header.Firmware_EntryPoint);
    Header.Firmware_Sum += AddBytesOfDWord(Header.Firmware_LoadAddr);
    Header.Firmware_Sum += AddBytesOfDWord(Header.Firmware_Length);

    for(i = 0; i <  InFileLen; i++) {
        Header.Firmware_Sum += AddBytesOfDWord(Out[i]);
    }
    
    Header.Firmware_Kennung = UBIK_KENNUNG;
    printf("\nUBIK-LoaderHeader:");
    printf("\n\tKennung:             0x%x", Header.Firmware_Kennung);
    printf("\n\tFirmware_Sum:        0x%x", Header.Firmware_Sum);
    printf("\n\tFirmware_EntryPoint: 0x%x", Header.Firmware_EntryPoint);  
    printf("\n\tFirmware_LoadAddr:   0x%x", Header.Firmware_LoadAddr);  
    printf("\n\tFirmware_Length:     %d",   Header.Firmware_Length); 

    fwrite(&Header, 1, sizeof(Header), fo);
    fwrite(Out, sizeof(unsigned int), InFileLen + (AppendBytes / (sizeof(unsigned int))), fo);
    fclose(fi);
    fclose(fo);
    free(Out);
    return 0;
}

/*-------------------------------------------------------------------------------------*\
 * Format 
    "$Version: 06.04.00";
    "$ProjectRevision: 1.43 $";
\*-------------------------------------------------------------------------------------*/
void ExtractVersion(FILE *fi, struct _update_firmware_header *Header) {
    unsigned int Fpos = ftell(fi);
    char VersionCmp[] = "$Version: ";
    char ProjectCmp[] = "$ProjectRevision: ";
    char Buffer[32];
	unsigned int ch;
    unsigned int VersionLen = strlen(VersionCmp);
    unsigned int ProjectLen = strlen(ProjectCmp);
    unsigned int VersionMajor, VersionMinor, Revision;

    unsigned int VersionPos = 0;
    unsigned int ProjectPos = 0;

    fseek(fi,0,SEEK_SET); 
    Header->VersionMajor = 0; 
    Header->VersionMinor = 0; 
    Header->Revision = 0;
    
    for(;ProjectPos != (unsigned)-1 || VersionPos != (unsigned)-1;) {
        ch = fgetc(fi);
        if(ch == EOF) {
            break;
        }
        if(VersionPos != (unsigned)-1) {
            if(ch == VersionCmp[VersionPos]) {
                VersionPos++;
                if(VersionPos == VersionLen) {
                    memset(Buffer, 0, sizeof(Buffer));
                    fread(Buffer, 1, sizeof("00.00.00") - 1, fi); 
                    sscanf(Buffer, "%02u.%02u", &VersionMajor, &VersionMinor);
                    Header->VersionMajor = VersionMajor;
                    Header->VersionMinor = VersionMinor;
                    VersionPos = (unsigned)-1;
                }
            } else {
                VersionPos = 0;
            }
        }
        if(ProjectPos != (unsigned)-1) {
            if(ch == ProjectCmp[ProjectPos]) {
                ProjectPos++;
                if(ProjectPos == ProjectLen) {
					memset(Buffer, 0, sizeof(Buffer));
                    fread(Buffer, sizeof("1.00 $") - 1, 1, fi); 
                    sscanf(Buffer, "1.%u", &Revision);
                    Header->Revision = Revision;
                    ProjectPos = (unsigned)-1;
                }
            } else {
                ProjectPos = 0;
            }
        }
    }
    fseek(fi,Fpos,SEEK_SET); 
}

/*-------------------------------------------------------------------------------------*\
  fuer Update-Format aus Bincode
\*-------------------------------------------------------------------------------------*/
unsigned int Create_UpdateFile(char *Infile, char *Outfile, unsigned int LoadAddr, unsigned int EntryAddr, unsigned int AppendFlag) {
    unsigned int InFileLen, i, *Out;
    FILE *fo, *fi;
    struct _update_firmware_header Header;

  
    printf("\nCreate Updatefile for Fritz!Card USB v2.x/M3/BT/Blackfin"); 
    
    Header.LadeAdresse    =  (unsigned int)LoadAddr; 
    Header.Einsprungpunkt =  (unsigned int)EntryAddr; 

    fi = fopen(Infile,"rb");
    if(!fi) {
        fprintf(stderr, "\nCan't load inputfile: '%s' ", Infile);
        return (unsigned int)-1;
    } 

    fo = fopen(Outfile,"wb");
    if(!fi) {
        fclose(fi);
        fprintf(stderr, "\nCan't write outputfile: '%s' ", Outfile);
        return (unsigned int)-1;
    } 
    ExtractVersion(fi, &Header);

    /*--- Länge des Infiles ---*/
    fseek(fi,0,SEEK_END); 
    InFileLen = ftell(fi);
    fseek(fi,0,SEEK_SET); 
    
    if(InFileLen & 0x3) {
        fclose(fi);
        fclose(fo);
        fprintf(stderr, "\ninvalid binary file");
        return (unsigned int)-1;
    }
 
    Out = (unsigned int *)malloc(InFileLen);
    if(!Out) {
        fclose(fi);
        fclose(fo);
        fprintf(stderr, "\nCan't reserve enough memory");
        return (unsigned int)-1;
    }

    if(AppendFlag != 0) {
        /*--- Anzahl Bytes so 'aufrunden', das der letzte Block auch exakt 254 Byte Nutzdaten enthaelt ---*/
        Header.AnzahlBytes = (((InFileLen + 253 + sizeof(Header)) / 254) * 254) - sizeof(Header);
    } else {
        Header.AnzahlBytes = InFileLen;
    }
    InFileLen = InFileLen / (sizeof(unsigned int)); 
    fread(Out, sizeof(unsigned int), InFileLen, fi); 

    Header.Pruefsumme  = AddBytesOfDWord((unsigned int)Header.Einsprungpunkt);
    Header.Pruefsumme += AddBytesOfDWord((unsigned int)Header.LadeAdresse);
    Header.Pruefsumme += AddBytesOfDWord(Header.AnzahlBytes);
    Header.Pruefsumme += (Header.VersionMajor & 0xff); 
    Header.Pruefsumme += (Header.VersionMinor & 0xff); 
    Header.Pruefsumme += (Header.Revision & 0xff) + ((Header.Revision >> 8) & 0xff); 
 
    for(i = 0; i <  InFileLen; i++) {
        Header.Pruefsumme += AddBytesOfDWord(Out[i]);
    }
    
    Header.Kennung = gFirmwareKennung;
    printf("\nFirmwareHeader: \
            \n\tKennung\t\t=\t0x%x  \
            \n\tPruefsumme\t=\t0x%x \
            \n\tLadeAdresse\t=\t0x%x \
            \n\tAnzahlBytes\t=\t%d      \
            \n\tEinsprungpunkt\t=\t0x%x  \
            \n\tVersionMajor\t=\t0x%x    \
            \n\tVersionMinor\t=\t0x%x    \
            \n\tRevision\t=\t0x%x\n",
        Header.Kennung,
        Header.Pruefsumme,
        Header.LadeAdresse,
        Header.AnzahlBytes,
        Header.Einsprungpunkt,
        Header.VersionMajor,
        Header.VersionMinor,
        Header.Revision
    );

    fwrite(&Header, 1, sizeof(Header), fo);
    fwrite(Out, sizeof(unsigned int), InFileLen, fo);
    fclose(fi);
    fclose(fo);
    free(Out);
    return 0;
}

/*-------------------------------------------------------------------------------------*\
    macht aus Updateformat ein Framefile
\*-------------------------------------------------------------------------------------*/
unsigned int Create_USBFramefile(char *Infile, char *Outfile, unsigned int AppendFlag) {
    FILE *in, *out;
    unsigned int Count, n, i;
    unsigned short Header, Block;
    unsigned int CheckSum, InFileLen;
    unsigned char *p;
    __packed struct _update_firmware_header *FirmwareHeader;
    unsigned char *Buffer;

    printf("\nCreate USB-Framefile for USB-Driver\n"); 
    if(AppendFlag) { 
        fprintf(stderr, "Make Downloadfile for appending following framefiles\n");
        if(AppendFlag > 1) { 
            fprintf(stderr, "with %d-%d additional blocks!\n",(AppendFlag - 2) * 3,((AppendFlag - 1) * 3) - 1);
        }
    }

    in  = fopen(Infile, "rb");
    if(in == NULL) {
        fprintf(stderr, "\nCan't load inputfile: '%s' ", Infile);
        return (unsigned int)-1;
    }
    out = fopen(Outfile, "wb");
    if(out == NULL) {
        fprintf(stderr, "\nCan't write outputfile: '%s' ", Outfile);
        return (unsigned int)-1;
    }

    /*--- Länge des Infiles ---*/
    fseek(in,0,SEEK_END); 
    InFileLen = ftell(in);
    fseek(in,0,SEEK_SET); 
    
    Buffer = malloc(InFileLen * 2);
    if(!Buffer) {
        fclose(in);
        fclose(out);
        fprintf(stderr, "\nCan't reserve enough memory");
        return (unsigned int)-1;
    }

    Count = fread(Buffer, 1, InFileLen, in);
    fclose(in);

    FirmwareHeader = (__packed struct _update_firmware_header *)Buffer;
#if 0
    printf("\nFirmwareHeader: \
            \n\tKennung\t\t=\t0x%x  \
            \n\tPruefsumme\t=\t0x%x \
            \n\tLadeAdresse\t=\t0x%x \
            \n\tAnzahlBytes\t=\t%d      \
            \n\tEinsprungpunkt\t=\t0x%x  \
            \n\tVersionMajor\t=\t0x%x    \
            \n\tVersionMinor\t=\t0x%x    \
            \n\tRevision\t=\t0x%x\n",
        FirmwareHeader->Kennung,
        FirmwareHeader->Pruefsumme,
        FirmwareHeader->LadeAdresse,
        FirmwareHeader->AnzahlBytes,
        FirmwareHeader->Einsprungpunkt,
        FirmwareHeader->VersionMajor,
        FirmwareHeader->VersionMinor,
        FirmwareHeader->Revision
    );
#endif    
    
    /*--- for(CheckSum = 0, n = sizeof(__packed struct _update_firmware_header) ; n < Count ; n++) ---*/
    for(CheckSum = 0, n = 2 * sizeof(unsigned int) ; n < Count ; n++)
        CheckSum += Buffer[n];

    printf("Calculated CheckSum is %x\n", CheckSum);

    Header = KENNBYTE_PROTO | 
             KENNBYTE_START | 
             KENNBYTE_END | 
             KENNBYTE_TRANSPARENT | 
             KENNBYTE_MESSAGE | 
             PARAM_CMD_UPDATE;
    Block = 0;

    for(p = Buffer ;; ) {
        unsigned int SendCount;

        if (Count == 0) {
            break;
        }
        fwrite(&Header, sizeof(Header), 1, out);

        SendCount = Count >= KENNBYTE_MAX_BLOCK_LEN - 2 ? 254 : Count;

        if(SendCount == KENNBYTE_MAX_BLOCK_LEN - 2) {
            fputc(0, out); /*--- länge == 256 ---*/
        } else {
            if(AppendFlag != 0) {
                fputc(0, out); /*--- länge == 256 ---*/
            } else {
                fputc(Count + 2, out); /*--- länge < 256 ---*/
            }    
        }
        fwrite((unsigned char *)&Block, sizeof(Block), 1, out);
        fwrite(p, 1, SendCount, out);

        p     += SendCount;
        Count -= SendCount;
        Block++;

        if((AppendFlag != 0) && (Count == 0)) {
            /*--- auffüllen, damit kompletter 254er Block ---*/
            for(i = 0; i < 254 - SendCount; i++){  
                fputc(0, out); 
            }    
            AppendFlag--;
            while (1) {
                if ((Block%3) == 0) {
                    AppendFlag--;
                }
                if (AppendFlag == 0) break;
                fwrite(&Header, sizeof(Header), 1, out);
                fputc(0, out); /*--- länge == 256 ---*/
                fwrite((unsigned char *)&Block, sizeof(Block), 1, out);
                for(i = 0; i < 254; i++){  
                    fputc(0, out); 
                }    
                Block++;
            }
            break;
        } else if(SendCount != KENNBYTE_MAX_BLOCK_LEN - 2) {
            /* Dummyblock für 259, 2*259, 3*259 Byte Bulk-Pakete anhängen (Diego schickt kein 0-Block)*/
            if(((SendCount + 5) & (64-1)) == (((Block-1) % 3) * 3)) { 
                fwrite(&Header, sizeof(Header), 1, out);
                fputc(2, out); /*--- länge ---*/
                fwrite((unsigned char *)&Block, sizeof(Block), 1, out);
            }
            break;
        }
    }
    fclose(out);
    free(Buffer);
    return 0;
}


/*-------------------------------------------------------------------------------------*\
  fuer Update-Format aus XILINX-File
\*-------------------------------------------------------------------------------------*/
unsigned int Create_XILINX_UpdateFile(char *Infile, char *Outfile) {
    FILE *fi, *fo;
    unsigned int RetVal;  
    struct _update_firmware_header FirmwareHeader;

    printf("\nCreate Updatefile from XILINX-File"); 

    fi = fopen(Infile,"rb");
    if(!fi) {
       fprintf(stderr, "\nCan't load inputfile: '%s'\n", Infile);
       return (unsigned int)-1;
    }
        
    fo = fopen(Outfile,"wb");
    if(!fi) {
       fclose(fi);
       fprintf(stderr, "\nCan't load outfile: '%s'\n", Outfile);
       return (unsigned int)-1;
    }

    FirmwareHeader.Kennung         = XILINX_KENNUNG;
    FirmwareHeader.Pruefsumme      = 0;
    FirmwareHeader.LadeAdresse     = 0;
    FirmwareHeader.AnzahlBytes     = 0;
    FirmwareHeader.Einsprungpunkt  = 0;
    FirmwareHeader.VersionMajor    = 1;
    FirmwareHeader.VersionMinor    = 0;
    FirmwareHeader.Revision        = 1;

    fwrite(&FirmwareHeader, sizeof(FirmwareHeader), 1, fo);

    RetVal = XBitter(fi, fo); 
    if(RetVal == FALSE) {
        fclose(fo);
        fclose(fi);
        return (unsigned int)-1;
    }

    FirmwareHeader.AnzahlBytes = ftell(fo) - sizeof(FirmwareHeader);
    fseek(fo, 0, SEEK_SET);

    printf("\nFirmwareHeader: \
            \n\tKennung\t\t=\t0x%x  \
            \n\tPruefsumme\t=\t0x%x \
            \n\tLadeAdresse\t=\t0x%x \
            \n\tAnzahlBytes\t=\t%d      \
            \n\tEinsprungpunkt\t=\t0x%x  \
            \n\tVersionMajor\t=\t0x%x    \
            \n\tVersionMinor\t=\t0x%x    \
            \n\tRevision\t=\t0x%x\n",
        FirmwareHeader.Kennung,
        FirmwareHeader.Pruefsumme,
        FirmwareHeader.LadeAdresse,
        FirmwareHeader.AnzahlBytes,
        FirmwareHeader.Einsprungpunkt,
        FirmwareHeader.VersionMajor,
        FirmwareHeader.VersionMinor,
        FirmwareHeader.Revision
    );

    fwrite(&FirmwareHeader, sizeof(FirmwareHeader), 1, fo);

    fclose(fo);
    fclose(fi);
    return RetVal == TRUE ? 0 : (unsigned int)(-1);
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned int ReadText(unsigned char *Text, FILE *fi) {
    unsigned int i = 0, c;

    do {
        c=  fgetc(fi);
        Text[i] = (unsigned char)c;
    } while ( Text[i++] != 0 && c != EOF);
    
    return c == (unsigned char)EOF ? FALSE : TRUE;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned int XBitter(FILE *fi, FILE *fo) {
    unsigned char Textbuffer[80];
    unsigned int  length_count = 0, new_header;
    unsigned int byte_counter, Patch; 
    unsigned int i, Val, c;

    /*--- skip 16 bytes ---*/
    if (fread(Textbuffer,sizeof(char),16, fi) != 16) {
        fprintf(stderr, "\nSkip-Fehler");
        return FALSE;
    }

    /*--- read design name ---*/
    if(!ReadText(Textbuffer, fi)) {
        fprintf(stderr, "\nFehler beim Lesen (Design-Name)");
        return FALSE;
    }

    printf("\nDesign: %s",Textbuffer);

    /*--- skip 3 bytes ---*/
    if (fread(Textbuffer,sizeof(char),3, fi) != 3) {
        fprintf(stderr, "\nSkip-Fehler");
        return FALSE;
    }

    /*--- read part name ---*/
    if(!ReadText(Textbuffer, fi)) {
        fprintf(stderr, "\nFehler beim Lesen (Part)");
        return FALSE;
    }
    printf("\nPart: %s",Textbuffer);

    /*--- skip 3 bytes ---*/
    if (fread(Textbuffer,sizeof(char),3, fi) != 3) {
        fprintf(stderr,"\nSkip-Fehler");
        return FALSE;
    }

    /*--- read design date ---*/
    if(!ReadText(Textbuffer, fi)) {
        fprintf(stderr,"\nFehler beim Design Date (1)");
        return FALSE;
    }
    printf("\nDate: %s",Textbuffer);

    /*--- skip 3 bytes ---*/
    if (fread(Textbuffer,sizeof(char),3, fi) != 3) {
        fprintf(stderr,"\nSkip-Fehler");
        return FALSE;
    }

    /*--- read design date ---*/
    if(!ReadText(Textbuffer, fi)){
        fprintf(stderr,"\nFehler beim Design Date (2)");
        return FALSE;
    }
    printf(" %s",Textbuffer);

    /*--- looking for fill byte ---*/
    Patch = 0;
    do {
        c = fgetc(fi); 
        if(c == EOF) {
            return 0; 
        }
        Textbuffer[Patch] = (unsigned char)c;
        /*--- Patch start ---*/
        switch(Textbuffer[Patch]) {
             case 'e':
                if(Patch) {
                    Patch = 0;
                }
                Patch++;
                break;
             case '\0':
                if(Patch) {
                    fprintf(stderr,"\nWarning: Patch used instead looking for Fillbyte");
                    Textbuffer[Patch] = 0xFF;
                }   
                break;
        }
        /*--- Patch end ---*/
    } while ( ((unsigned char) Textbuffer[Patch]) != 0xFF);

    /*--- read preamble code and length count ---*/
    if (fread(Textbuffer,sizeof(char),4, fi) != 4) {
        fprintf(stderr,"\nFehler beim Lesen der Laenge (2)");
        return FALSE;
    }

     length_count = 0;
     for(i=0;i<4;i++) {
         length_count = (length_count << 8) + ((unsigned char) Textbuffer[i]);
     }
     /*--- printf("\nLength Count: %lu (0x%x) bits",length_count, length_count); ---*/
     length_count = ((length_count >> 8) & 0x00FFFFFF) << 3;

     printf("\nLength Count: %u (0x%x) bits",length_count, length_count);

    /*--- 40 Bit Header Aufbau: 0xFF 0x2<l> 0x<ll> 0x<ll> 0x<l>F ---*/ 
    /*--- 24-Bit-ll = laenge in bit ---*/
    /*--- fill byte ---*/ 
    Textbuffer[0] = 0xFF;
    /* preamble, length counter , fill bits */
    new_header = ((length_count << 4) & 0x0FFFFFF0) | 0x2000000F;
    for ( i = 4;i > 0;i-- ) {
        Textbuffer[i] = (unsigned char) (new_header & 0xFF);
        new_header = new_header >> 8;
    }

    byte_counter =  length_count >> 3; 

    printf("\nWrite XILINX-Header:5 byte");
    if(fwrite(Textbuffer , sizeof(char), 5, fo) != 5) {
        fprintf(stderr,"\nFehler beim Schreiben!");
        return FALSE;
    }

    printf("\nWrite XILINX-Data: %d byte", byte_counter);
    for(i = 0; i < byte_counter - 1; i++) {
        Val = fgetc(fi);
        if(Val == EOF) {
            fprintf(stderr,"\nFehler beim Lesen(Byte= %d) -> ignorieren ???", i);
            /*--- return FALSE; ---*/
        }
        if(fputc(Val, fo) == EOF) {
            fprintf(stderr,"\nFehler beim Schreiben(Byte=%d)!", i);
            return FALSE;
        }
    }
    return TRUE;
}
