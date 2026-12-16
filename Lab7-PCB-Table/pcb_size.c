#include <stdio.h>
#include <stddef.h>

// Same structure as pcb_table.c: used only to check size and padding
struct PCB {
    int pid;
    char state;
    int pc;
    int cpu_registers[4];
    int burst_time;
};

#define SHOW(f) printf("offset of %-14s = %zu\n", #f, offsetof(struct PCB, f))

int main() {
    printf("sizeof(struct PCB)       = %zu bytes\n", sizeof(struct PCB));
    SHOW(pid);
    SHOW(state);
    SHOW(pc);
    SHOW(cpu_registers);
    SHOW(burst_time);
    return 0;
}
