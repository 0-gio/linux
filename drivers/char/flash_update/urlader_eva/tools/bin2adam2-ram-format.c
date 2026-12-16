#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

#define TAG_LITTLE      0xFEEDFA42
#define TAG_COMPRESSED  0xFEED1281
#define TAG_PRE_IPTYPE  0xFEED4950

#define VERSION 2

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
struct _adam2_ram_load_format_header {
    unsigned int tag;
    unsigned int data_len;
    unsigned int load_addr;
};

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
struct _adam2_ram_load_format_tail {
    unsigned int checksum;
    unsigned int data_len;
    unsigned int exec_addr;
};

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
int main(int argc, char *argv[]) {

    FILE *in, *out;
    char *input_file = NULL;
    char *output_file = NULL;

    int size, i, silent = 0;
    unsigned int sum;

    struct _adam2_ram_load_format_header H;
    struct _adam2_ram_load_format_tail T;

    unsigned char *image;
    struct stat   file_info;

    H.tag = TAG_LITTLE;

    for( i = 1 ; i < argc ; i++) {
        if(argv[i][0] == '-') {
            switch(argv[i][1]) {
                case 'i': /*--- input file ---*/
                    input_file = argv[++i];
                    break;
                case 'o': /*--- output file ---*/
                    output_file = argv[++i];
                    break;
                case 'l':
                    H.load_addr = htoi(argv[++i]);
                    break;
                case 'e':
                    T.exec_addr = htoi(argv[++i]);
                    break;
                case 's':
                    silent = 1;
                    break;
                case 'c':
                    H.tag = TAG_COMPRESSED; 
                    break;
                case 'v':
                    printf("AVM: Version %d\n", VERSION);
                    break;
                case 'p':
                    H.tag = TAG_PRE_IPTYPE;
                    break;

            }
        }
    }

    if (!silent) {
        if (H.tag == TAG_COMPRESSED)
            printf("make compressed image!\n");
        printf("[%s]: input %s output %s load 0x%x entry 0x%x\n", argv[0], input_file, output_file, H.load_addr, T.exec_addr);
    }

    in = fopen(input_file, "r");
    if(in == NULL) {
        fprintf(stderr, "[%s]: cant open input file %s\n", argv[0], input_file);
        return 2;
    }

    if (stat(input_file, &file_info)) {
        fprintf(stderr, "Error no fileinfo %s\n", input_file);
        return 3;
    }

    image = (unsigned char *)malloc(file_info.st_size);
    if (!image) {
        fprintf(stderr, "Error no Memory for image\n");
        return 4;
    }

    out = fopen(output_file, "w");
    if(out == NULL) {
        fprintf(stderr, "[%s]: cant open output file %s\n", argv[0], output_file);
        return 5;
    }

    size = fread(image, 1, file_info.st_size, in);
    fclose(in);

    H.data_len = size;
    T.data_len = 0;

    sum  = H.data_len;
    sum += H.load_addr;
    for(i = 0 ; i < H.data_len ; i++) {
        sum += image[i] & 0xFF;
    }
    T.checksum = (unsigned int)-sum;

    fwrite((unsigned char *)&H, sizeof(H), 1, out);
    fwrite(image, 1, size, out);
    fwrite((unsigned char *)&T, sizeof(T), 1, out);
    fclose(out);
    free(image);
    return 0;
}

