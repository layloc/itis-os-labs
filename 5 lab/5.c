#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>

void print_dir(const char *path) {
    DIR *d = opendir(path);
    if (!d) {
        perror("Cannot open directory");
        return;
    }

    printf("Directory: %s\n", path);

    struct dirent *entry;
    while ((entry = readdir(d)) != NULL) {
        printf("%s\n", entry->d_name);
    }

    if (closedir(d) != 0)
        perror("Cannot close directory");
}

int main(int argc, char *argv[]) {
    printf("Current directory:\n");
    print_dir(".");

    if (argc == 2) {
        printf("\nParameter directory:\n");
        print_dir(argv[1]);
    }

    return 0;
}
