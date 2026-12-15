#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <sys/types.h>
#include <sys/stat.h>
#if !defined(WIN32)
#include <unistd.h>
#endif

#include "hw.h"

#define TAG_DEBUG   0x11000000
#define TAG_REGCFG  0x22000000
#define TAG_IDWNLD  0x33000000
#define TAG_CDWNLD  0x44000000
#define TAG_DWNLD   0x55000000
#define TAG_IFCFG   0x66000000
#define TAG_START   0x77000000

#define FLAG_RST    0x00800000
#define FLAG_CFG    0x00700000
#define FLAG_CFG2   0x00400000
#define FLAG_CFG1   0x00200000
#define FLAG_CFG0   0x00100000
#define FLAG_SDBG   0x00080000
#define FLAG_DBG    0x00040000
#define FLAG_DEC    0x00020000
#define FLAG_START  0x00010000

unsigned int bigEndian = 1;
unsigned int silent = 1;
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int be_lfix(unsigned int i) {
    if (bigEndian) {
        return (((i >> 24) & 0xFF) <<  0) |
               (((i >> 16) & 0xFF) <<  8) |
               (((i >>  8) & 0xFF) << 16) |
               (((i >>  0) & 0xFF) << 24);
    } else {
        return i;
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int htoi(char *p) {
    unsigned int value = 0;
    if(*p == '0' && (p[1] == 'x' || p[1] == 'X')) {
        if(!p || !*p) return value; if(*p == '0') p++;
        if(!p || !*p) return value; if(*p == 'x') p++;
        for( ;; ) {
            if(!p || !*p) return value;
            value <<= 4;
            if(*p >= '0' && *p <= '9')
                value |= *p - '0';
            else if(*p >= 'a' && *p <= 'f')
                value |= *p - 'a' + 10;
            else if(*p >= 'A' && *p <= 'F')
                value |= *p - 'A' + 10;
            else
                break;
            p++;
        }
        return value;
    }
    return atoi(p);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int get_parameter(char *line, unsigned int *address, unsigned int *value) {

    char *psrc = line;
    char str_address[256], *pstr_address;
    char str_value[256], *pstr_value;

    pstr_address = str_address;
    pstr_value = str_value;

    while(psrc && *psrc && ((*psrc == ' ') || (*psrc == '\t')))  /*--- skip spaces ---*/
        psrc++;

    while(psrc && *psrc && (*psrc != ' ') && (*psrc != '\t') && (*psrc != '\n') && (*psrc != '\r')) /*--- copy all chars, include spaces ---*/
        *pstr_address++ = *psrc++;

    *pstr_address = 0;      /*--- terminate Address ---*/

    while(psrc && *psrc && ((*psrc == ' ') || (*psrc == '\t')))  /*--- skip spaces ---*/
        psrc++;

    while(psrc && *psrc && (*psrc != ' ') && (*psrc != '\t') && (*psrc != '\n') && (*psrc != '\r')) /*--- copy all chars, include spaces ---*/
        *pstr_value++ = *psrc++;

    *pstr_value = 0;      /*--- terminate Address ---*/

    if (!silent) printf("[get_parameter] address -%s- value -%s-\n", str_address, str_value);

    *address = htoi(str_address);
    *value   = htoi(str_value);

    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#define MAX_PARAMETER   256
#define LINE_LEN        512
#define TAG_COMMENT     '#'

struct _config_ {
    unsigned int address;
    unsigned int value;
};

struct _config_ parameter[256];

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void print_help(void) {

    printf("\nar9_spi_boot\n");

#ifdef WIN32
    printf("(C) Copyright 2010 AVM Date: %s\n", __TIMESTAMP__);
#else
    printf("(C) Copyright 2010 AVM Date: %s Time %s\n", __DATE__, __TIME__);
#endif

    printf("\nerstellt einen Urlader, der vom ar9/vr9 aus dem SPI-Flash gebootet werden kann\n");
    printf("\nuse: ar9_spi_boot -i urlader_file -o output_file -c config_file\n");

}

int main(int argc, char *argv[]) {

    FILE *in, *out, *config;
    char *input_file = NULL;
    char *output_file = NULL;
    char *config_file = NULL;

    int errorcode = 0;
    int file_size, size, i;
    long append, fill_to = 0;
    unsigned int tag;
    unsigned int load_address = 0x81000000, exec_address = 0x81000000;
    unsigned int address, value;

    unsigned char *image;
    struct stat   file_info;
    unsigned long  filepos;

    char line[LINE_LEN];

    if (argc == 1) {
        print_help();
        return 0;
    }

    for( i = 1 ; i < argc ; i++) {
        if(argv[i][0] == '-') {
            switch(argv[i][1]) {
                case 'c': /*--- config file ---*/
                    config_file = argv[++i];
                    break;
                case 'i': /*--- input file ---*/
                    input_file = argv[++i];
                    break;
                case 'o': /*--- output file ---*/
                    output_file = argv[++i];
                    break;
                case 'l':
                    load_address = htoi(argv[++i]);
                    break;
                case 'e':
                    exec_address = htoi(argv[++i]);
                    break;
                case 's':
                    silent = 0;
                    break;
                case 'a':       /*--- wenn das Outputfile eine bestimmte Länge haben soll ---*/
                    fill_to = htoi(argv[++i]);
                    break;
                case 'v':
                    printf("AVM: Version %d\n", 1);

            }
        }
    }

    config = fopen(config_file, "rt");
    if(config == NULL) {
        fprintf(stderr, "[%s]: cant open config file %s\n", argv[0], config_file);
        return 2;
    }

    in = fopen(input_file, "rb");
    if(in == NULL) {
        fprintf(stderr, "[%s]: cant open input file %s\n", argv[0], input_file);
        return 2;
    }

    if (stat(input_file, &file_info)) {
        fprintf(stderr, "Error no fileinfo %s\n", input_file);
        return 3;
    }

    /*--- der Bootloader des AR9 hat einen Fehler, die Länge der Firmware muss durch 128 teilbar sein ---*/
    file_size = file_info.st_size;
    if (file_size % 128) {
        if (!silent) printf("[%s] ACHTUNG size kein vielfaches 128 %d\n", argv[0], file_size % 128);
        file_size = (file_size & ~(128-1)) + 128;
    }

    image = (unsigned char *)malloc(file_size);
    if (!image) {
        fprintf(stderr, "Error no Memory for image\n");
        return 4;
    }

    memset(image, 0xFF, file_size);

    out = fopen(output_file, "wb");
    if(out == NULL) {
        fprintf(stderr, "[%s]: cant open output file %s\n", argv[0], output_file);
        return 5;
    }

    /*--- das Config-Tag ---*/
    tag = TAG_REGCFG|FLAG_SDBG|FLAG_DBG;
    tag = tag|(0xffff-(tag>>16));
    tag = be_lfix(tag);
    fwrite(&tag, 1, sizeof(unsigned int), out);
    if (!silent)   printf("[%s] tag 0x%x sizeof(unsigned int) %d\n", argv[0], tag, (unsigned int)sizeof(unsigned int));

    size = 0;
    while (fgets(line, LINE_LEN, config) && (size < MAX_PARAMETER)) {

        if (line[0] == TAG_COMMENT)     /* ist erstes Zeichen '#' können wir die nächste Zeile lesen */
            continue;

        get_parameter(line, &address, &value);
        if (!address && !value)
            continue;

        /*--- printf("address 0x%x value 0x%x\n", address, value); ---*/
        parameter[size].address = address;
        parameter[size].value = value;
        size++;

    }

    /*--- die Config-Size ---*/
    if (!silent)  printf("[%s] size 0x%x 0x%x\n", argv[0], size, be_lfix(2 * size * sizeof(unsigned int)));
    tag = be_lfix(2 * size * sizeof(unsigned int));
    fwrite(&tag, 1, sizeof(unsigned int), out);

    /*--- die Config ---*/
    for(i = 0; i < size; i++) {
        /*--- printf("parameter[%d].address 0x%x\n", i,  parameter[i].address); ---*/
        address = be_lfix(parameter[i].address);
        fwrite(&address, 1, sizeof(unsigned int), out);
        /*--- printf("parameter[%d].value 0x%x\n", i, parameter[i].value); ---*/
        value = be_lfix(parameter[i].value);
        fwrite(&value, 1, sizeof(unsigned int), out);
    }

    /*--- das Download-Tag ---*/
    tag = TAG_DWNLD|FLAG_SDBG|FLAG_START;
    tag = tag|(0xffff-(tag>>16));
    tag = be_lfix(tag);
    fwrite(&tag, 1, sizeof(unsigned int), out);
    if (!silent)   printf("[%s] DWNLD tag 0x%x\n", argv[0], tag);

    /*--- die Size - zuerst das Image lesen ---*/
    size = fread(image, 1, file_info.st_size, in);

    tag = be_lfix(file_size + sizeof(unsigned int));     /*--- die Länge der Ladeadresse addieren - file_size schreiben---*/
    fwrite(&tag, 1, sizeof(unsigned int), out);
    if (!silent)   
        printf("[%s] size 0x%08x tag 0x%08x filesize 0x%x\n", argv[0], size, tag, file_size);

    /*--- die Ladeadresse ---*/
    tag = be_lfix(load_address);
    fwrite(&tag, 1, sizeof(unsigned int), out);
    if (!silent)   printf("[%s] ldaddress 0x%x 0x%x\n", argv[0], tag, load_address);

    filepos = ftell(out);
    if (filepos != VR9_SPI_LOAD_HEADER_OFFSET) {
        printf("[Error]: das Programm passt nicht zur eingesetzen Config - wenden sie sich an AVM!\n");
        goto exit;
    }

    /*--- das binfile schreiben ACHTUNG: file_size schreiben - das ist die Korrigierte länge ---*/
    fwrite(image, 1, file_size, out);

    /*--- das Start-Tag - size immer 4 ---*/
    tag = TAG_START|FLAG_SDBG;
    tag = tag|(0xffff-(tag>>16));
    tag = be_lfix(tag);
    fwrite(&tag, 1, sizeof(unsigned int), out);
    if (!silent)   printf("[%s] DWNLD tag 0x%x\n", argv[0], tag);

    /*--- size ---*/
    tag = be_lfix(4);
    fwrite(&tag, 1, sizeof(unsigned int), out);

    /*--- die Ladeadresse ---*/
    tag = be_lfix(exec_address);
    fwrite(&tag, 1, sizeof(unsigned int), out);
    if (!silent)  printf("[%s] execaddress 0x%x 0x%x\n", argv[0], tag, exec_address);

    if (fill_to > ftell(out)) {
        char *buffer;

        append = fill_to - ftell(out);

        buffer = (char *)malloc(append);
        if (buffer) { 
            memset(buffer, 0xFF, append);

            fwrite(buffer, sizeof(char), append, out);
            free(buffer);
        } else {
            errorcode = 6;
            goto exit;
        }
    }

exit:
    fclose(in);
    fclose(config);
    fclose(out);
    free(image);
    return errorcode;
}

