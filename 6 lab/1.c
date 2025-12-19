#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>
#include <time.h>

void print_info(const char *label) {
    struct timeval tv;
    gettimeofday(&tv, NULL);

    struct tm *tm_info = localtime(&tv.tv_sec);
    char buffer[64];
    strftime(buffer, sizeof(buffer), "%H:%M:%S", tm_info);

    printf("%s | PID: %d | PPID: %d | Time: %s:%03ld\n",
           label, getpid(), getppid(), buffer, tv.tv_usec / 1000);
}

int main() {
    pid_t pid1, pid2;

    pid1 = fork();
    if (pid1 < 0) {
        perror("fork");
        exit(1);
    }

    if (pid1 == 0) {
        print_info("Child 1");
        exit(0);
    }

    pid2 = fork();
    if (pid2 < 0) {
        perror("fork");
        exit(1);
    }

    if (pid2 == 0) {
        print_info("Child 2");
        exit(0);
    }

    print_info("Parent");

    printf("\n--- Running ps -x ---\n");
    system("ps -x");

    return 0;
}
