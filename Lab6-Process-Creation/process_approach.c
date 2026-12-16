#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

// Simplified function: performs a simple two-number addition
void calculate_sum(int a, int b, int id) {
    int total = a + b;
    printf("[Child Process %d] Math: %d + %d = %d\n", id, a, b, total);
}

int main() {
    pid_t pid1, pid2, pid3;
    printf("[Parent Process] Forking children to perform parallel calculations...\n\n");

    // Process 1: calculates 10 + 5
    pid1 = fork();
    if (pid1 == 0) {
        calculate_sum(10, 5, 1);
        return 0;   // Child 1 finishes and exits
    }

    // Process 2: calculates 50 + 25
    pid2 = fork();
    if (pid2 == 0) {
        calculate_sum(50, 25, 2);
        return 0;   // Child 2 finishes and exits
    }

    // Process 3: calculates 100 + 200
    pid3 = fork();
    if (pid3 == 0) {
        calculate_sum(100, 200, 3);
        return 0;   // Child 3 finishes and exits
    }

    // Parent waits for all three children to finish
    wait(NULL);
    wait(NULL);
    wait(NULL);

    printf("\n[Parent Process] All children finished their work. Exiting.\n");
    return 0;
}
