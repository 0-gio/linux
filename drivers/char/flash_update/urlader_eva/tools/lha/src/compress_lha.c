/*-------------------------------------------------------------------------------------*\

    $Header$

    $Id$

    $Log$

\*-------------------------------------------------------------------------------------*/
#define LHA_MAIN_SRC

#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

#include "lha.h"

static int error_occurred;

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static void init_variable(void)     /* Added N.Watazaki */
{
/* options */
    quiet           = FALSE;
    text_mode       = FALSE;
    verbose         = 0;
    noexec          = FALSE;    /* debugging option */
    force           = FALSE;

    compress_method = LZHUFF7_METHOD_NUM;

    header_level    = 1;        /* level 1 */
    quiet_mode      = 0;

/* view command flags */
    verbose_listing = FALSE;

/* extract command flags */
    output_to_stdout = FALSE;

/* append command flags */
    new_archive         = FALSE;
    update_if_newer     = FALSE;
    delete_after_append = FALSE;
    generic_format      = FALSE;

    recover_archive_when_interrupt          = FALSE;
    remove_extracting_file_when_interrupt   = FALSE;
    get_filename_from_stdin                 = FALSE;
    ignore_directory                        = FALSE;
    exclude_files                           = NULL;
    verify_mode                             = FALSE;

    noconvertcase                           = FALSE;

    extract_directory = NULL;
    temporary_fd = -1;

#if BACKUP_OLD_ARCHIVE
    backup_old_archive = TRUE;
#else
    backup_old_archive = FALSE;
#endif

    extract_broken_archive = FALSE;
}

struct lha_header {
    unsigned int    unpacked_len;
    unsigned int    packed_len;
    unsigned short  crc;
    unsigned short  magic_version;
};

/*------------------------------------------------------------------------------------------*\
 * lha Compression für den Kernel der F!Box
 *
 * es wird die lha- compressionversion -lh7- benutzt -> 64kB Dictionary
 * der lha- Header wird nicht benötigt, stattdessen gibt es einen Miniheader -> struct lha_header
 *
\*------------------------------------------------------------------------------------------*/
int main(int argc, char *argv[]) {
    FILE *in, *out;
    int silent = 0;
    int i;
    char method[6];
    char *input_file = NULL;
    char *output_file = NULL;
    size_t  original_size;

    struct stat         file_info;
    struct lha_header   hdr;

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

    init_variable();       
    make_crctable();

    in = fopen(input_file, "r");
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
        fprintf(stderr, "[%s] cant get fileinfo\n", input_file);
        return 4;
    }

    /*--- die Header- Infos schreiben wir später ---*/
    fseek(out, sizeof(struct lha_header), SEEK_SET);

    hdr.unpacked_len = file_info.st_size;

    hdr.crc = encode_lzhuf(in, out, hdr.unpacked_len, &original_size, &hdr.packed_len, input_file, method);
    if (hdr.unpacked_len != original_size) {
        fprintf(stderr, "filelength error\n");
        fclose(in);
        fclose(out);
        return 5;
    }

    printf("crc %x packed_len %d size %d\n", hdr.crc, hdr.packed_len, original_size);
    /*--- nun können die Header- Infos geschrieben werden ---*/
    fseek(out, 0, SEEK_SET);

    hdr.magic_version   = 1;

    fwrite((unsigned char *)&hdr, sizeof(struct lha_header), sizeof(char), out);

    fclose(in);
    fclose(out);
    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void lha_exit(int status) {
    /*--- cleanup(); ---*/
    exit(status);
}
 
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void message(char *fmt, ...) {
    int errno_sv = errno;
    va_list v;

    fprintf(stderr, "LHa: ");

    va_init(v, fmt);
    vfprintf(stderr, fmt, v);
    va_end(v);

    fputs("\n", stderr);

    errno =  errno_sv;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void warning(char *fmt, ...) {
    int errno_sv = errno;
    va_list v;

    fprintf(stderr, "LHa: Warning: ");

    va_init(v, fmt);
    vfprintf(stderr, fmt, v);
    va_end(v);

    fputs("\n", stderr);

    errno =  errno_sv;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void error(char *fmt, ...) {
    int errno_sv = errno;
    va_list v;

    fprintf(stderr, "LHa: Error: ");

    va_init(v, fmt);
    vfprintf(stderr, fmt, v);
    va_end(v);

    fputs("\n", stderr);

    error_occurred = 1;

    errno =  errno_sv;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void fatal_error(char *fmt, ...) {
    int errno_sv = errno;
    va_list v;

    fprintf(stderr, "LHa: Fatal error: ");

    va_init(v, fmt);
    vfprintf(stderr, fmt, v);
    va_end(v);

    if (errno)
        fprintf(stderr, ": %s\n", strerror(errno_sv));
    else
        fputs("\n", stderr);

    exit(1);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void * xmalloc(size_t size) {
    void *p = malloc(size);
    if (!p)
        fatal_error("Not enough memory");
    return p;
}

