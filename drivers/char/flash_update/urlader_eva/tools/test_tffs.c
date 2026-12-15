/*------------------------------------------------------------------------------------------*\
 * erstellt eine Konfigurationsdatei, die ins Flash der Fritz!Box gebrannt werden kann      *
\*------------------------------------------------------------------------------------------*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "tags.h"
#include "urlader_config_errors.h"

/*------------------------------------------------------------------------------------------*\
 * eine kleine Krücke um auch unter Windows eine Urlader_version anzuzeigen
 * normalerweise wird der Urlader mit den Tools zuerst unter Linux übersetzt, dann unter
 * Windows. Dadurch existiert urlader_version.h dann auch unter Windows
\*------------------------------------------------------------------------------------------*/
#include "urlader_version.h"

#ifdef WIN32
#include "time.h"
#endif

#define TRUE            1
#define FALSE           0
#define LINE_LEN        256
#define MAX_ENV_ENTRIES 256


static int silent = 0;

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
void SkipSpaces(char **ptr) {
    while((**ptr==' ')||(**ptr=='\t')) (*ptr)++;
}

int islower(char c) {
    return((c>='a')&&(c<='z'));
}        
  
int isupper(char c) {
    return((c>='A')&&(c<='Z'));
}      

int isalpha(char c) {
    return(isupper(c)||islower(c));
}

int isdigit(char c) {
    return((c>='0')&&(c<='9'));
}    

int isxdigit(char c) {

    if (isdigit(c) || ((c>='a')&&(c<='f')) || ((c>='A')&&(c<='F')))  
        return(TRUE);
    else
        return(FALSE);   
}    

unsigned int atox(char *str, unsigned int *num, int base) {

	unsigned int tmp  =  0;
    char    c;
  
    /*--- diesen Sonderfall gilt es zu beachten ---*/
    if (!str || !*str)
        return FALSE;

    SkipSpaces(&str);

    if (!base) {
        if ((str[0] == '0') && ((str[1]&0x5f) == 'X')) {
            base = 16;
            str += 2;
        } else
            base = 10;
    }

    while(*str) {
        c = *str++;
        if ((c == ',') || (c == ' ') || (c == ':'))     /*--- environmentvariablen sind durch ',' getrennt ---*/
            break;
        if (!isxdigit(c))                       /*--- darf nicht sein ---*/
            return FALSE;
        if (isalpha(c) && (base == 16)) {
            c &= 0x5f;
            c -= 'A' - 10;
        } else if (isdigit(c)) {
            c -= '0';
        } else
            return FALSE;
        tmp *= base;
        tmp += c;
    }
    *num = tmp;
    return TRUE;
}

struct _TFFS_Entry {
    unsigned short ID;
    unsigned short Length;
};
    
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int main(int argc, char *argv[]) {

    FILE *input = 0;
    int  j, len, error = 0;
    unsigned int i;
    unsigned int offset = 0;
    unsigned int debug = FALSE;
    unsigned int big_endian = FALSE;
    char *input_file = NULL;
    struct _TFFS_Entry  tffs_entry;
    
#ifndef _DEBUG
    if (argc == 1) {
        return ERR_HELP;
    }
#endif

    for( j = 1 ; j < argc ; j++) {
        if(argv[j][0] == '-') {
            switch(argv[j][1]) {
                case 'f':
                    input_file = argv[++j];
                    break;
                case 'o':
                    if (!atox(argv[++j], &offset, 0)) {
                        fprintf(stderr, "[%s] cant set offset 0x%x %s\n", argv[0], offset, argv[j]);
                    } else
                        printf("Offset 0x%x\n", offset);
                    break;
                case 'b':
                    big_endian=TRUE;
                    break;
                case 'd':
                    debug=TRUE;
                    break;
                case 'h':
                default:
                    fprintf(stderr, "USAGE - %s  -f <file>  [ -o <offset> ]  [ -b (big endian) ]  [ -d (debug) ]\n", argv[0]);
                    break;
            }
        }
    }

    if (debug) printf("[%s]: input %s\n", argv[0], input_file);

    input = fopen(input_file, "r");
    if(input == NULL) {
        fprintf(stderr, "[%s]: cant open input file %s\n", argv[0], input_file);
        return -ERR_CONF_FILE;
    }

    if (offset) {
        if (fseek(input, offset, SEEK_SET)) {
            fprintf(stderr, "[%s]: error set offset 0x%x\n", argv[0], offset);
            error = -ERR_CONF_FILE;
            goto exit;
        }
    }

    while (1) {
        len = fread(&tffs_entry, sizeof(struct _TFFS_Entry), 1, input);
        if (len != 1) {
            fprintf(stderr, "[%s] ERROR: read from file %s len %d\n", argv[0], input_file, len);
            error = -ERR_OUTPUT_FILE;
            goto exit;
        }
        if(big_endian) {
            tffs_entry.ID     = ((tffs_entry.ID     & 0xFF) << 8) | (tffs_entry.ID     >> 8);
            tffs_entry.Length = ((tffs_entry.Length & 0xFF) << 8) | (tffs_entry.Length >> 8);
        }
        printf("TFFS ID 0x%x len %d at offset 0x%x\n", tffs_entry.ID, tffs_entry.Length, offset);
        if (tffs_entry.Length % sizeof(unsigned short))
            offset += tffs_entry.Length % sizeof(unsigned short);
        offset += tffs_entry.Length + sizeof(struct _TFFS_Entry);
        if (debug) printf("next offset 0x%x (offset%4) %d\n", offset, offset % sizeof(unsigned int));
        if (offset % sizeof(unsigned int)) {
            offset += (offset % sizeof(unsigned int));
            if(debug) printf("new offset 0x%x\n", offset);
        }
        if (tffs_entry.ID == (unsigned short)(-1))
            break;
        if (fseek(input, offset, SEEK_SET)) {
            fprintf(stderr, "[%s]: error set offset 0x%x\n", argv[0], offset);
            error = -ERR_CONF_FILE;
            goto exit;
        }
    }

exit:
    if (input)    
        fclose(input);

    return error;
    
}
