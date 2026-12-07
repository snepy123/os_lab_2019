#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    pid_t pid = fork();
    if (pid == 0) {
        printf("Child (PID %d) finished.\n", getpid());
        exit(0); 
    } else if (pid > 0) {
        printf("Parent (PID %d) created child %d.\n", getpid(), pid);
        printf("Parent is sleeping. Check 'ps -ef | grep Z' in another terminal!\n");
        sleep(30); 
    }
    return 0;
}