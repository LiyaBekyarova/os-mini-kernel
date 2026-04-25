#ifndef MINI_OS_H
#define MINI_OS_H

#include <ucontext.h>

#define STACK_SIZE  65536
#define MAX_TASKS   10
#define TIMER_INTERVAL_MS 10

typedef enum {
    READY,
    RUNNING
} task_state_t;

typedef struct tcb {
    ucontext_t   context;
    char        *stack;
    int          id;
    task_state_t state;
    struct tcb  *next;
    struct tcb  *prev;
} tcb_t;

void *initlibrary(void);
int create_task(void (*start_routine)(void));
void start_scheduler(void);

#endif