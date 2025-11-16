#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

int main() {
    char cmd[100];
    char *argv[64];
    while (1) {
        printf("myshell$ ");
        fgets(cmd, sizeof(cmd), stdin);
        cmd[strcspn(cmd, "\n")] = 0; // ตัด newline

        if (strcmp(cmd, "exit") == 0)
            break;

        pid_t pid = fork();
        if (pid == 0) {
            execlp(cmd, cmd, NULL);
            perror("exec failed");
            return 1;
        } else {
            wait(NULL);
        }
    }
    return 0;
}
