#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

// Exercise 5
void hello() {
    printf("Hello from file1!\n");
}

// Exercise 1
void exercise1() {
    printf("=== Exercise 1: fork() ===\n");
    fflush(stdout);
    pid_t pid = fork();
    if (pid == 0) {
        printf("This is the child process. PID: %d\n", getpid());
    } else if (pid > 0) {
        printf("This is the parent process. PID: %d\n", getpid());
        wait(NULL);
    } else {
        printf("Fork failed!\n");
    }
    if (pid == 0) exit(0);
}

// Exercise 5
void exercise5() {
    printf("\n=== Exercise 5: Linker ===\n");
    hello();
}

// Exercise 6
void exercise6() {
    printf("\n=== Exercise 6: Loader ===\n");
    printf("This is a simple program.\n");
    printf("Dynamic libraries used by this program (ldd):\n");
    fflush(stdout);
    char path[1024], cmd[1100];
    ssize_t n = readlink("/proc/self/exe", path, sizeof(path) - 1);
    if (n > 0) {
        path[n] = '\0';
        snprintf(cmd, sizeof(cmd), "ldd '%s'", path);
        system(cmd);
    }
}

int main() {
    exercise1();
    exercise5();
    exercise6();
    return 0;
}
