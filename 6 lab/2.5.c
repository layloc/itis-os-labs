#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_CMD 256
#define MAX_ARGS 32

int main() {
    char input[MAX_CMD];

    while (1) {
        printf("cmd> ");
        fflush(stdout);

        if (!fgets(input, sizeof(input), stdin)) {
            break; // EOF
        }

        // Удаляем \n
        input[strcspn(input, "\n")] = '\0';

        // Пустой ввод
        if (strlen(input) == 0)
            continue;

        // Команда выхода
        if (strcmp(input, "exit") == 0)
            break;

        // Разбор строки на аргументы
        char *args[MAX_ARGS];
        int i = 0;

        char *token = strtok(input, " ");
        while (token != NULL && i < MAX_ARGS - 1) {
            args[i++] = token;
            token = strtok(NULL, " ");
        }
        args[i] = NULL;

        pid_t pid = fork();
        if (pid < 0) {
            perror("fork");
            continue;
        }

        if (pid == 0) {
            // Дочерний
            execvp(args[0], args);
            perror("execvp failed");
            exit(1);
        }

        // Родитель – ждём завершения
        wait(NULL);
    }

    return 0;
}
