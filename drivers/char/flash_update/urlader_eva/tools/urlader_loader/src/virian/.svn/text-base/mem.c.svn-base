


/*------------------------------------------------------------------------------------------*\
 *
\*------------------------------------------------------------------------------------------*/
const unsigned int ram_pattern[4] = {0x00000000, 0x0000ffff, 0xffff0000, 0xffffffff};

void write_pattern(void) __attribute__((pure));

void write_pattern(void) {

    register volatile unsigned int *addr = (volatile unsigned int *)0xa0002000;
    register unsigned int count, count16, count64, count256;
    register const unsigned int *pattern = ram_pattern;

    count = count16 = count64 = count256 = 0;

    while (count < 1024) {
        switch (count & 0xF) {
            case 0:
                *addr = pattern[0];
                break;
            case 4:
                *addr = pattern[1];
                break;
            case 8:
                *addr = pattern[2];
                break;
            case 12:
                *addr = pattern[3];
                break;
            case 1:
            case 5:
            case 9:
            case 13:
                *addr = pattern[count16 % 4];
                break;
            case 2:
            case 6:
            case 10:
            case 14:
                *addr = pattern[count64 % 4];
                break;
            case 3:
            case 7:
            case 11:
            case 15:
                *addr = pattern[count256 % 4];
                break;
        }
        addr++;
        count++;
        if (!(count %  16)) count16++;
        if (!(count %  64)) count64++;
        if (!(count % 256)) count256++;
    }
}
