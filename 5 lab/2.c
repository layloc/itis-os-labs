#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <output_file>\n", argv[0]);
        return 1;
    }

    FILE *f = fopen(argv[1], "w");
    if (!f) {
        perror("Cannot open file");
        return 1;
    }

    printf("Type text. For exit: Ctrl+F (code 6).\n");

    int c;
    while ((c = getc(stdin)) != EOF) {
        if (c == 6) break;  // ctrl f = ascii 6
        if (fputc(c, f) == EOF) {
            perror("Write error");
            fclose(f);
            return 1;
        }
    }

    if (fclose(f) != 0) {
        perror("Error closing file");
        return 1;
    }

    return 0;
}
