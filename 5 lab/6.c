#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#include <errno.h>
#include <time.h>

long long dir_count = 0;
long long file_count = 0;
int found = 0;

void print_file_info(const char *path, const struct stat *st) {
    char timebuf[64];
    struct tm *tm_info = localtime(&st->st_mtime);
    strftime(timebuf, sizeof(timebuf), "%Y-%m-%d %H:%M:%S", tm_info);

    printf("\n=== FOUND FILE ===\n");
    printf("Path:  %s\n", path);
    printf("Name:  %s\n", strrchr(path, '/') ? strrchr(path, '/') + 1 : path);
    printf("Size:  %ld bytes\n", st->st_size);
    printf("Inode: %ld\n", st->st_ino);
    printf("Date:  %s\n", timebuf);

    printf("Permissions: ");
    printf( (st->st_mode & S_IRUSR) ? "r" : "-");
    printf( (st->st_mode & S_IWUSR) ? "w" : "-");
    printf( (st->st_mode & S_IXUSR) ? "x" : "-");
    printf( (st->st_mode & S_IRGRP) ? "r" : "-");
    printf( (st->st_mode & S_IWGRP) ? "w" : "-");
    printf( (st->st_mode & S_IXGRP) ? "x" : "-");
    printf( (st->st_mode & S_IROTH) ? "r" : "-");
    printf( (st->st_mode & S_IWOTH) ? "w" : "-");
    printf( (st->st_mode & S_IXOTH) ? "x" : "-");
    printf("\n\n");
}

void search(const char *dirpath, const char *target) {
    DIR *dir = opendir(dirpath);
    if (!dir) {
        perror("Cannot open directory");
        return;
    }

    dir_count++;

    struct dirent *entry;
    char path[4096];

    while ((entry = readdir(dir)) != NULL) {
        // Пропустить . и ..
        if (strcmp(entry->d_name, ".") == 0 ||
            strcmp(entry->d_name, "..") == 0)
            continue;

        snprintf(path, sizeof(path), "%s/%s", dirpath, entry->d_name);

        struct stat st;

        if (lstat(path, &st) != 0) {
            perror("stat error");
            continue;
        }

        if (S_ISDIR(st.st_mode)) {
            // рекурсивный обход
            search(path, target);
        } else if (S_ISREG(st.st_mode)) {
            file_count++;

            if (strcmp(entry->d_name, target) == 0) {
                print_file_info(path, &st);
                found = 1;
            }
        }
    }

    closedir(dir);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <directory> <filename>\n", argv[0]);
        return 1;
    }

    printf("Searching for \"%s\" in \"%s\" ...\n", argv[2], argv[1]);

    search(argv[1], argv[2]);

    printf("Total directories scanned: %lld\n", dir_count);
    printf("Total files scanned:       %lld\n", file_count);

    if (!found)
        printf("\nFile not found.\n");

    return 0;
}
