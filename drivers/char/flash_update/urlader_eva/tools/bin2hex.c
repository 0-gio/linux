#include <stdio.h>
#include <string.h>

#define IMAGE_SIZE  (64*1024)
unsigned int image[IMAGE_SIZE];

int main(int argc, char *argv[]) {
    FILE *in, *out;
    int size, i;

    if(argc != 3)
        return 1;

    in = fopen(argv[1], "r");
    out = fopen(argv[2], "w");

    if(!in || !out)
        return 2;

    size = fread((unsigned char *)image, 1, sizeof(image), in);
    if (size > IMAGE_SIZE) {
        return 3;
    }
    fclose(in);

    size += 3; size >>= 2;

    fprintf(out, "unsigned int urlader[] = {");
    for( i = 0 ; i < size ; i++) {
        if((i % 16) == 0)
            fprintf(out, "\n\t");
        fprintf(out, "0x%08X", image[i]);
        if(i != size - 1)
            fprintf(out, ", ");
    }
    fprintf(out, "\n};\n");
    fclose(out);
    return 0;
}

