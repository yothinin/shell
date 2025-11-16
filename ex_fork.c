#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main (int argc, char *argv[]) {

  printf ("1. main pid: %d\n", getpid());

  int pid = fork();
  if (pid < 0) {
    fprintf (stderr, "fork Failed\n");
    exit (1);
  } else if (pid == 0)
    printf ("2. child pid: %d\n", getpid());
  else
    printf ("3. parent pid: %d\n", getpid());

  return 0;

}
