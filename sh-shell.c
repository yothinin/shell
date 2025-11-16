#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

int main() {
    char cmd[1024]; // เพิ่มขนาดเผื่อคำสั่งยาว
    while (1) {
        printf("myshell$ ");
        if (!fgets(cmd, sizeof(cmd), stdin))
            break;

        cmd[strcspn(cmd, "\n")] = 0; // ตัด newline

        if (strcmp(cmd, "exit") == 0)
            break;

        pid_t pid = fork();
        if (pid == 0) {
            // ใช้ sh -c "cmd"
            execlp("sh", "sh", "-c", cmd, NULL);
            perror("exec failed");
            return 1;
        } else if (pid > 0) {
            wait(NULL);
        } else {
            perror("fork failed");
        }
    }
    return 0;
}
