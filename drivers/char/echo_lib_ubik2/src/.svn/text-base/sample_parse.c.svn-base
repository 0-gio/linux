#include <stdio.h>
#include <stdlib.h>

#define SEPERATE_STR " \t\r\n,;"
/*--------------------------------------------------------------------------------*\
 * type: 0 bin 1 txt
 * blksize: gewuenschte blksize in samples
 * ret: gelesene Anzahl der Samples
\*--------------------------------------------------------------------------------*/
int sample_load(char *file, unsigned int type, unsigned int blksize, void (*sample_parsed)(short *buf, unsigned smp_cnt)){
    unsigned char c, smp_str[7], smp_idx = 0;
    unsigned char *buffer;
    int cnt = 0, buf_idx = 0;
    FILE *fp;
    enum {smp_collect_sign, smp_search_seperator, smp_final } txt_state = smp_collect_sign;

    buffer = malloc(blksize * sizeof(short));
    if(buffer == NULL) {
         printf("[sample_load]: malloc failed %d\n", blksize);
        return 0;
    }
    /*--- printf("[sample_load]: open file '%s' type=%d\n", file, type); ---*/
    fp = fopen(file, "rb");
    if(fp == NULL) {
        free(buffer);
        printf("[sample_load] failed: could not open file '%s'\n", file);
        return 0;
    }
    /* Disable parameter checking */
    /* Von Anfang an lesen */
    for(;;) {
        unsigned int len;
        if(type == 0) {
            len = fread(buffer, 1, blksize * sizeof(short), fp);
            /*--- printf("[sample_load] %d'\n", len); ---*/
            if(len == 0) {
                break;
            }
            sample_parsed((short *)buffer, len / sizeof(short));
            cnt += len / sizeof(short);
        } else {
            int val;
            if(fread(&c, sizeof(c), 1, fp) == 0){
                txt_state = smp_final;
            }
            switch(txt_state) {
                case smp_collect_sign:
                    if(((c >= '0') && (c <= '9')) || ((smp_idx == 0) && ((c == '+') || (c == '-'))) ){
                        if(smp_idx > sizeof(smp_str) - 1) {
                            smp_str[6] = 0;
                            printf("error on parse txt (value greater 16 bit): %s%c\n", smp_str, c);
                            smp_idx   = 0;
                            txt_state = smp_search_seperator;
                            break;
                        }
                        smp_str[smp_idx++] = c;
                        break;
                    }
                    /*--- kein break; ---*/
                 case smp_final:
                    if(smp_idx) {
                        smp_str[smp_idx] = 0;
                        if(!((smp_idx == 1) && ((c == '+') || (c == '-')))) {
                            smp_idx = 0;
                            sscanf((char *)smp_str, "%d", &val);
                            if(buf_idx >= blksize * sizeof(short)) {
                                sample_parsed((short *)buffer, buf_idx / sizeof(short));
                                cnt += buf_idx / sizeof(short);
                                buf_idx = 0;
                            }
                            buffer[buf_idx++] = val & 0xFF;
                            buffer[buf_idx++] = val >> 8;
                        }
                        smp_idx   = 0;
                    }
                    if(txt_state == smp_final) {
                        break;
                    }
                    txt_state = smp_search_seperator;
                    /*--- kein break; ---*/
                case smp_search_seperator: {
                    unsigned char *p = (unsigned char *)SEPERATE_STR;
                    int found = 0;
                    while(*p) {
                        if(c == *p++) { found = 1; break;}
                    }
                    if(found) {
                        txt_state = smp_collect_sign;
                    }
                    break;
                }
            }
            if(txt_state == smp_final) {
                break;
            }
        }
    }
    if(buf_idx) {
        sample_parsed((short *)buffer, buf_idx / sizeof(short));
        cnt += buf_idx / sizeof(short);
    }
    free(buffer);
    fclose(fp);

    /*--- printf("[sample_load]: sample_cnt %d\n", cnt); ---*/
    return cnt;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void sample_print(char *prefix, short *x, int len) {
    int i, cnt = 0;

    printf("%s[%d]=\n", prefix, len);
    for(i = 0; i < len; i++) {
        printf("% -6d, ", x[i]);
        if(++cnt == 8) {
            cnt = 0;
            printf("\n");
        }
    }
    printf("\n");
}
