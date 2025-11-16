#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main (int argc, char *argv[]) {

    printf ("1. main pid: %d\n", getpid());

    int pid = fork();
    if (pid < 0) {
        fprintf (stderr, "fork Failed\n");
        exit (1);
    }
    else if (pid == 0) {
        // Child process
        printf ("2. child pid: %d\n", getpid());

        // รัน top แบบ non-interactive (หรือ -b เพื่อ batch mode)
        // สามารถใช้ execlp, execvp, execv ฯลฯ
        execlp("top", "top", "-b", "-n", "1", NULL);

        // ถ้า exec ล้มเหลว
        perror("execlp failed");
        exit(1);
    }
    else {
        // Parent process
        printf ("3. parent pid: %d\n", getpid());

        // ถ้าอยากให้ parent รอ child จบ
        wait(NULL);
        printf("Parent: child finished\n");
    }

    return 0;
}
