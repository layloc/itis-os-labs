#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <src> <dest>\n", argv[0]);
        return 1;
    }
    FILE *src = fopen(argv[1], "r");
    if (!src) {
        perror("Cannot open source file");
        return 1;
    }
    FILE *dst = fopen(argv[2], "w");
    if (!dst) {
        perror("Cannot open destination file");
        fclose(src);
        return 1;
    }
    int c;
    while ((c = getc(src)) != EOF) {
        if (putc(c, dst) == EOF) {
            perror("Write error");
            fclose(src);
            fclose(dst);
            return 1;
        }
    }
    if (ferror(src)) {
        perror("Read error");
        fclose(src);
        fclose(dst);
        return 1;
    }
    fclose(src);
    fclose(dst);
    
    struct stat st;
    if (stat(argv[1], &st) == 0) {
        chmod(argv[2], st.st_mode);
    }
    return 0;
}
