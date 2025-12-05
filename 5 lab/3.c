#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <file> <N>\n", argv[0]);
        return 1;
    }

    int N = atoi(argv[2]);
    FILE *f = fopen(argv[1], "r");
    if (!f) {
        perror("Cannot open file");
        return 1;
    }

    int c, lineCount = 0;

    while ((c = fgetc(f)) != EOF) {
        putc(c, stdout);

        if (c == '\n') {
            lineCount++;
            if (N > 0 && lineCount >= N) {
                printf("\n--- press any key to continue ---");
                getchar();
                printf("\n");
                lineCount = 0;
            }
        }
    }

    if (ferror(f)) {
        perror("Read error");
        fclose(f);
        return 1;
    }

    fclose(f);
    return 0;
}
