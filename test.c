#include <stdio.h>
#include "miniOS.h"

void task_plus(void)
{
    while (1) {
        printf("+");
        fflush(stdout);
    }
}

void task_minus(void)
{
    while (1) {
        printf("-");
        fflush(stdout);
    }
}

int main(void)
{
    printf("=== Тест на мини ядро на ОС ===\n\n");

    if (initlibrary() == NULL) {
        fprintf(stderr, "Грешка при инициализация!\n");
        return 1;
    }

    if (create_task(task_plus) != 0) {
        fprintf(stderr, "Грешка при създаване на задача 0!\n");
        return 1;
    }

    if (create_task(task_minus) != 0) {
        fprintf(stderr, "Грешка при създаване на задача 1!\n");
        return 1;
    }

    printf("\nСтартиране на задачите...\n");
    printf("(Натисни Ctrl+C за да спреш)\n\n");

    start_scheduler();

    printf("\n\n=== Всички задачи приключиха ===\n");
    return 0;
}