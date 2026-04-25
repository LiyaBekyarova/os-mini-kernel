#include <stdio.h>
#include "miniOS.h"

void task_plus(void)
{
    int count = 0;
    while (1) {
        count++;
        if (count % 100000 == 0) {
            printf("+");
            fflush(stdout);
        }
    }
}

void task_minus(void)
{
    int count = 0;
    while (1) {
        count++;
        if (count % 100000 == 0) {
            printf("-");
            fflush(stdout);
        }
    }
}

void task_exclaim(void)
{
     int count = 0;
    while (1) {
        count++;
        if (count % 100000 == 0) {
            printf("!");
            fflush(stdout);
        }
    }
}

int main(void)
{
    printf("=== Mini OS Kernel Test ===\n\n");

    if (initlibrary() == NULL) {
        fprintf(stderr, "Error during initialization!\n");
        return 1;
    }

    if (create_task(task_plus) != 0) {
        fprintf(stderr, "Error creating task 0!\n");
        return 1;
    }

    if (create_task(task_minus) != 0) {
        fprintf(stderr, "Error creating task 1!\n");
        return 1;
    }
    if (create_task(task_exclaim) != 0) {
    fprintf(stderr, "Error creating task 2!\n");
    return 1;
    }
    printf("\nStarting tasks...\n");
    printf("(Press Ctrl+C to stop)\n\n");

    start_scheduler();

    printf("\n\n=== All tasks completed ===\n");
    return 0;
}