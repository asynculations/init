#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/mount.h>
int main(void) {
    setvbuf(stdout, NULL, _IONBF, 0);
    printf("Starting init...");

    mount("proc", "/proc", "proc", 0, NULL);
    mount("sysfs", "/sys", "sysfs", 0, NULL);

    while (1) {
        pid_t pid = fork();
        if (pid == 0) {
            char *args[] ={"-bash", NULL};
            execvp("/bin/bash", args);

            char *fallback[] = {"-sh", NULL };
            execvp("/bin.sh", fallback);
            exit(1);
        } else {
            int status;
            pid_t wpid;

            while ((wpid = waitpid(-1, &status, 0)) > 0) {
                if (wpid == pid) {
                    printf("Concluded session.\n");
                    break;
                }
            }
        }


    }
}
