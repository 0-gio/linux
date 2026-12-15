/*------------------------------------------------------------------------------------------*\
 *
 *      $Id: bin2iic.c 1.12 2004/04/20 11:28:52Z mpommerenke Exp $
 *
 *      $Log: bin2iic.c $
 *      Revision 1.12  2004/04/20 11:28:52Z  mpommerenke
 *      Revision 1.11  2004/03/29 13:24:20Z  mpommerenke
 *      Revision 1.10  2004/03/03 14:44:22Z  mpommerenke
 *      Revision 1.9  2004/02/27 14:22:47Z  mpommerenke
 *      Revision 1.8  2004/02/27 08:15:06Z  mpommerenke
 *      Revision 1.7  2004/02/16 13:24:51Z  mpommerenke
 *      Revision 1.6  2004/02/13 15:30:21Z  mpommerenke
 *      Revision 1.5  2004/02/12 10:33:55Z  mpommerenke
 *      Revision 1.4  2004/02/04 17:32:59Z  mpommerenke
 *      Revision 1.3  2004/02/03 09:19:21Z  mpommerenke
 *      Revision 1.2  2004/02/02 10:33:35Z  mpommerenke
 *
\*------------------------------------------------------------------------------------------*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "load_file.h"

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if 0
typedef struct i2c_load_header {
    unsigned int kennung;
#define I2C_KENNUNG     0xabcd1423
    unsigned int length;
    unsigned int dest;
} I2C_LOAD_HEADER_t;
#endif

char iic[64 * 1024];


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int atoh(char *p) {
    unsigned int value;
    if(p == NULL)
        return 0;
    if(p[0] != '0' || p[1] != 'x')
        return atoi(p);

    p += 2;
    value = 0;

    while(*p && ((*p >= 'A' && *p <= 'F') || (*p >= '0' && *p <= '9') || (*p >= 'a' && *p <= 'f'))) {
        value <<= 4;
        if(*p >= '0' && *p <= '9')
            value |= *p - '0';
        else if(*p >= 'A' && *p <= 'F')
            value |= *p - 'A' + 10;
        else if(*p >= 'a' && *p <= 'f')
            value |= *p - 'a' + 10;
        else
            break;
        p++;
    }
    return value;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int _atoh(char *p) {
    unsigned int value;

    value = 0;
    /*--- printf("_atoh(%s) -->", p); ---*/

    while(*p && ((*p >= 'A' && *p <= 'F') || (*p >= '0' && *p <= '9') || (*p >= 'a' && *p <= 'f'))) {
        value <<= 4;
        if(*p >= '0' && *p <= '9')
            value |= *p - '0';
        else if(*p >= 'A' && *p <= 'F')
            value |= *p - 'A' + 10;
        else if(*p >= 'a' && *p <= 'f')
            value |= *p - 'a' + 10;
        else
            break;
        p++;
    }
    /*--- printf("0x%08x\n", value); ---*/
    return value;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int swap(unsigned int i) {
    union {
        unsigned char c[4];
        unsigned int  i;
    } u1, u2;
    u1.i = i;
    u2.c[0] = u1.c[3];
    u2.c[1] = u1.c[2];
    u2.c[2] = u1.c[1];
    u2.c[3] = u1.c[0];
    return u2.i;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int hex_file_read(FILE *in, unsigned int *load_addr, char *iic) {
    char Buffer[256], *p;
    unsigned int value;
    unsigned int size = 0;
    unsigned int addr;
    enum _state {
        wait_for_data,
        first_read_data,
        read_data
    } state;

    state = wait_for_data;
    while(!feof(in)) {
        fgets(Buffer, sizeof(Buffer), in);
        if(feof(in))
            break;
        switch(state) {
            case wait_for_data:
                if(strstr(Buffer, "Contents of section")) 
                    state = first_read_data;
                break;

            case first_read_data:
            case read_data:
#define SKIP_SPACE()                while(*p && (*p == '\t' || *p == ' ')) p++; if(*p == 0) continue;
#define SKIP_NON_SPACE()            while(*p && *p != '\t' && *p != ' ') p++; if(*p == 0) continue;

                p = Buffer;
                SKIP_SPACE();

                addr = _atoh(p);
                if(state == first_read_data) {
                    *load_addr = addr;
                }

                SKIP_NON_SPACE();
                SKIP_SPACE();
                value = _atoh(p);
                value = swap(value);
                memcpy(iic, &value, sizeof(unsigned int));
                size += sizeof(unsigned int);
                iic  += sizeof(unsigned int);
                addr += sizeof(unsigned int);


                SKIP_NON_SPACE();
                SKIP_SPACE();
                value = _atoh(p);
                value = swap(value);
                memcpy(iic, &value, sizeof(unsigned int));
                size += sizeof(unsigned int);
                iic  += sizeof(unsigned int);
                addr += sizeof(unsigned int);

                SKIP_NON_SPACE();
                SKIP_SPACE();
                value = _atoh(p);
                value = swap(value);
                memcpy(iic, &value, sizeof(unsigned int));
                size += sizeof(unsigned int);
                iic  += sizeof(unsigned int);
                addr += sizeof(unsigned int);

                SKIP_NON_SPACE();
                SKIP_SPACE();
                value = _atoh(p);
                value = swap(value);
                memcpy(iic, &value, sizeof(unsigned int));
                size += sizeof(unsigned int);
                iic  += sizeof(unsigned int);
                addr += sizeof(unsigned int);

                state = read_data;
                break;
        }
    }
    addr -= 4;
    size -= 4;
    if((addr - *load_addr) != size)
        printf("internal error !\n");
    /*--- size += 15; ---*/
    /*--- size &= ~15; ---*/
    printf("\t[addr 0x%08x to 0x%08x (%u/0x%x Bytes]\n", *load_addr, addr, size, size);
    return size;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if !defined(NO_MAIN)
int main(int argc, char *argv[]) {
    FILE *in, *out, *proc = NULL;
    unsigned int file_size;
    unsigned int count;
    unsigned int tmp;
    char *output_file = NULL;
    char *proc_file = NULL;
    char *first_input_file[10] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
    char *first_input_file_buffer[10] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
    unsigned int first_input_file_length[10];
    unsigned int first_input_file_entry[10];
    unsigned int first_input_file_count = 0;
    unsigned int debug_flags = 0;

    char *second_input_file[10] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
    unsigned int second_input_file_count = 0;
    char *theard_input_file[10] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
    unsigned int theard_input_file_count = 0;
    unsigned int load_addr = 0xA0000100, entry_addr = 0xA0000100;
    unsigned int upper_addr;
    unsigned int file_count;

    Ar7_I2C_Load    I2C_Load;
    Ar7_Ti_I2C_Load Ti_I2C_Load;
    Ubik_Load       Load;

    for(count = 1 ; count < argc ; count++) {
        if(!strcmp(argv[count], "--output")) {
            output_file       = argv[++count];
        } else if(!strcmp(argv[count], "--procfile")) {
            proc_file         = argv[++count];
        } else if(!strcmp(argv[count], "--first")) {
            first_input_file[first_input_file_count++]  = argv[++count];
        } else if(!strcmp(argv[count], "--second")) {
            second_input_file[second_input_file_count++] = argv[++count];
        } else if(!strcmp(argv[count], "--theard")) {
            theard_input_file[theard_input_file_count++] = argv[++count];
        } else if(!strcmp(argv[count], "--entry")) {
            entry_addr = atoh(argv[++count]);
        } else if(!strcmp(argv[count], "--debug")) {
            debug_flags = 1;
        }
    }

    out = fopen(output_file, "wb");
    if(!out)
        return -1;

    if(proc_file) {
        proc = fopen(proc_file, "w+");
        if(!proc)
            return -1;
    }

    printf("%s: create I2C Image (c) AVM Berlin 2004:\n", argv[0]);
    /*--------------------------------------------------------------------------------------*\
    \*--------------------------------------------------------------------------------------*/
    for(file_count = 0 ; file_count < first_input_file_count ; file_count++) {
        in  = fopen(first_input_file[file_count], "r");
        if(!in) {
            fprintf(stderr, "%s: failed to open input file %s\n", argv[0], first_input_file[file_count]);
            return -1;
        }
        first_input_file_buffer[file_count] = malloc(64 * 1024);
        first_input_file_length[file_count] = hex_file_read(in, &first_input_file_entry[file_count], first_input_file_buffer[file_count]);
        fclose(in);
    }

    /*--------------------------------------------------------------------------------------*\
    \*--------------------------------------------------------------------------------------*/
    for(file_count = 0, upper_addr = 0, load_addr = 0 ; file_count < first_input_file_count ; file_count++) {
        if(file_count > 0) {
            load_addr = first_input_file_entry[file_count] - first_input_file_entry[file_count - 1];
                printf("load offset = 0x%x\n", load_addr);
        }
        memcpy(iic + load_addr, first_input_file_buffer[file_count], first_input_file_length[file_count]);
    }
    file_count--;

    upper_addr = first_input_file_entry[file_count] + first_input_file_length[file_count];
    load_addr  = first_input_file_entry[0];
    file_size  = upper_addr - load_addr;

    /*--------------------------------------------------------------------------------------*\
    \*--------------------------------------------------------------------------------------*/
    if(upper_addr > 0xa0000f00) {
        fprintf(stderr, "%s: first input file too large, is 0x%x max 0x%x\n", argv[0], upper_addr, 0xa0000ef0);
        exit(-1);
    }

    /*--------------------------------------------------------------------------------------*\
    \*--------------------------------------------------------------------------------------*/
    if(proc) {
        Load.Kennung  = 0xA2348765;
        Load.CheckSum = 0;
        Load.Entry    = 0;
        Load.Load     = 0;
        Load.Length   = 0;
        tmp = fwrite(&Load, sizeof(Load), 1, proc);
        /*--- printf("iic file pos = 0x%x\n", ftell(out)); ---*/
        printf("%u Load Header (%lu bytes) written to '%s'\n", tmp, sizeof(Load), "proc");
    }

    Ti_I2C_Load.Length   = file_size;
    Ti_I2C_Load.Refresh  = 0x00000177;
    Ti_I2C_Load.Params   = 0x00006100;
    Ti_I2C_Load.Stack    = 0xA0000FFC;
    Ti_I2C_Load.Load     = load_addr;
    Ti_I2C_Load.Entry    = entry_addr;

    if(debug_flags) printf("[1] iic file pos = 0x%x\n", (unsigned int)ftell(out));
    tmp = fwrite(&Ti_I2C_Load, sizeof(Ti_I2C_Load), 1, out);
    if(proc) fwrite(&Ti_I2C_Load, sizeof(Ti_I2C_Load), 1, proc);
    printf("%u Ti_I2C_Load Header (%lu bytes) written to '%s'\n", tmp, sizeof(Ti_I2C_Load), "proc and out");

    if(debug_flags) printf("[2] iic file pos = 0x%x\n", (unsigned int)ftell(out));
    fwrite(iic, sizeof(unsigned char), file_size, out);
    if(proc) fwrite(iic, sizeof(unsigned char), file_size, proc);

    printf("\tfirst IIC part writen (%u bytes, %lu bytes header, entry 0x%08X, load 0x%08X)\n", 
            file_size, sizeof(unsigned int) * 6, entry_addr, load_addr);

    if(debug_flags) printf("[3] iic file pos = 0x%x\n", (unsigned int)ftell(out));
    tmp = (unsigned int)ftell(out);
    while((unsigned int)ftell(out) & 0x0F) {
        fputc(0xFF, out); /*--- 16 Byte align ---*/
        if(proc) fputc(0xFF, proc); /*--- 16 Byte align ---*/
    }
    printf("\tadd %u padding bytes\n", (unsigned int)ftell(out) - tmp);
    printf("\tload offset to next segment: 0x%08x\n", (unsigned int)ftell(out));

    /*--------------------------------------------------------------------------------------*\
    \*--------------------------------------------------------------------------------------*/
    for(file_count = 0, upper_addr = 0, load_addr = (unsigned int)-1 ; file_count < second_input_file_count ; file_count++) {
        unsigned int addr, size;
        in  = fopen(second_input_file[file_count], "r");
        if(!in) {
            fprintf(stderr, "%s: failed to open input file %s\n", argv[0], second_input_file[file_count]);
            return -1;
        }

        size = hex_file_read(in, &addr, iic);
        fclose(in);
        if(addr < load_addr)
            load_addr = addr;
        if(addr + size > upper_addr)
            upper_addr = addr + size;
    }
    file_size = upper_addr - load_addr;

    if(debug_flags) printf("[4] iic file pos = 0x%x\n", (unsigned int)ftell(out));
    I2C_Load.Kennung   = I2C_KENNUNG;
    I2C_Load.Length    = file_size;
    I2C_Load.Addr      = load_addr;
    I2C_Load.Type      = CodeType_MIPS;
    I2C_Load.Reserved  = 0;
    fwrite(&I2C_Load, sizeof(I2C_Load), 1, out);
    if(proc) fwrite(&I2C_Load, sizeof(I2C_Load), 1, proc);

    if(debug_flags) printf("[5] iic file pos = 0x%x\n", (unsigned int)ftell(out));
    fwrite(iic, sizeof(unsigned char), file_size, out);
    if(proc) fwrite(iic, sizeof(unsigned char), file_size, proc);

    if(debug_flags) printf("[6] iic file pos = 0x%x\n", (unsigned int)ftell(out));
    printf("\tsecond IIC part writen (%u bytes, %lu bytes header, load 0x%08X)\n", 
            file_size, sizeof(unsigned int) * 3, load_addr);

    tmp = (unsigned int)ftell(out);
    while((unsigned int)ftell(out) & 0x0F) {
        fputc(0xFF, out); /*--- 16 Byte align ---*/
        if(proc) fputc(0xFF, proc); /*--- 16 Byte align ---*/
    }
    printf("\tadd %u padding bytes\n", (unsigned int)ftell(out) - tmp);
    printf("\tload offset to next segment: 0x%08x\n", (unsigned int)ftell(out));

    printf("file_count %d second_input_file_count %d\n", file_count, second_input_file_count);
    /*--------------------------------------------------------------------------------------*\
    \*--------------------------------------------------------------------------------------*/
#if 0
    for(file_count = 0, upper_addr = 0, load_addr = (unsigned int)-1 ; file_count < second_input_file_count ; file_count++) {
        unsigned int addr, size;

        printf("try to open third\n");
        in  = fopen(theard_input_file[file_count], "r");
        if(!in) {
            fprintf(stderr, "%s: failed to open input file %s\n", argv[0], theard_input_file[file_count]);
            return -1;
        }
        size = hex_file_read(in, &addr, iic);
        fclose(in);
        if(addr < load_addr)
            load_addr = addr;
        if(addr + size > upper_addr)
            upper_addr = addr + size;
    }
    file_size = upper_addr - load_addr;

    if(debug_flags) printf("[6] iic file pos = 0x%x\n", (unsigned int)ftell(out));
    I2C_Load.Kennung   = I2C_KENNUNG;
    I2C_Load.Length    = file_size;
    I2C_Load.Addr      = load_addr;
    I2C_Load.Type      = CodeType_MIPS;
    I2C_Load.Reserved  = 0;
    fwrite(&I2C_Load, sizeof(I2C_Load), 1, out);
    if(proc) fwrite(&I2C_Load, sizeof(I2C_Load), 1, proc);

    if(debug_flags) printf("[7] iic file pos = 0x%x\n", (unsigned int)ftell(out));
    fwrite(iic, sizeof(unsigned char), file_size, out);
    if(proc) fwrite(iic, sizeof(unsigned char), file_size, proc);

    printf("\ttheard IIC part writen (%u bytes, %lu bytes header, load 0x%08X)\n", 
            file_size, sizeof(unsigned int) * 3, load_addr);

#endif

    file_size = (unsigned int)ftell(out);

    printf("\t%u bytes written to output file %s\n", (unsigned int)ftell(out), output_file);
    /*--------------------------------------------------------------------------------------*\
    \*--------------------------------------------------------------------------------------*/
    fclose(out);

    if(proc) {
        unsigned int sum, count;

        /*----------------------------------------------------------------------------------*\
         * Aufbau des Load Headers:
         * 32-Bit   KENNUNG
         * 32-Bit   Summe alles Bytes (auﬂer ersten 8)
         * 32-Bit   Entry Point     (hier 0)
         * 32-Bit   Load Addr       (hier 0)
         * 32-Bit   Firmware Length
        \*----------------------------------------------------------------------------------*/
        rewind(proc);

        Load.Kennung  = 0xA2348765;
        Load.CheckSum = 0;
        Load.Entry    = 0;
        Load.Load     = 0;
        Load.Length   = file_size;
        fwrite(&Load, sizeof(Load), 1, proc);
        printf("\tfile size = 0x%08x\n", file_size);

        rewind(proc);
        for(count = 0 ; count < 2 * sizeof(unsigned int) ; count++)
            fgetc(proc);
        for(sum = 0, count = 0 ; count < 3 * sizeof(unsigned int); count++) 
            sum += fgetc(proc);

        /*--- printf("\theader check sum is 0x%08X (count = %u bytes)\n", sum, count); ---*/

        for(count = 0 ; !feof(proc) ; count++) {
            unsigned int ch = fgetc(proc);
            if(feof(proc))
                break;
            sum += ch;
            /*--- if((count & 0xFF) == 0) printf(" %08x ", sum); ---*/
        }
        /*--- printf("\tcheck sum is 0x%08X (count = %u bytes)\n", sum, count); ---*/

        rewind(proc);
        Load.Kennung  = 0xA2348765;
        Load.CheckSum = sum;
        Load.Entry    = 0;
        Load.Load     = 0;
        Load.Length   = file_size;
        fwrite(&Load, sizeof(Load), 1, proc);

        printf("\theader written (pos = %u)\n", (unsigned int)ftell(proc));
        fclose(proc);
    }

    return 0;

}
#endif /*--- #if !defined(NO_MAIN) ---*/
