#define _GNU_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <sys/time.h>
#include <string.h>
#include "miniOS.h"

static tcb_t tasks[MAX_TASKS];
static int task_count = 0;
static tcb_t *current_task = NULL;
static tcb_t *last_task = NULL;
static ucontext_t main_context;

static void scheduler(void)
{
    if (current_task == NULL || task_count == 0) {
        return;
    }
    tcb_t *prev_task = current_task;
    prev_task->state = READY;
    current_task = current_task->next;
    current_task->state = RUNNING;

    printf(" [main] ");
    fflush(stdout);

    swapcontext(&(prev_task->context), &(current_task->context));
}

static void timer_handler(int signum)
{
    (void)signum;
    scheduler();
}

static void setup_timer(void)
{
    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = timer_handler;
    sa.sa_flags = SA_RESTART;
    sigaction(SIGALRM, &sa, NULL);

    struct itimerval timer;
    timer.it_interval.tv_sec = 0;
    timer.it_interval.tv_usec = TIMER_INTERVAL_MS * 1000;
    timer.it_value.tv_sec = 0;
    timer.it_value.tv_usec = TIMER_INTERVAL_MS * 1000;
    setitimer(ITIMER_REAL, &timer, NULL);
}

void *initlibrary(void)
{
    task_count = 0;
    current_task = NULL;

    if (getcontext(&main_context) == -1) {
        perror("getcontext failed");
        return NULL;
    }

    setup_timer();
    printf("[mini Kernel] Library initialized successfully.\n");
    return (void *)&main_context;
}

int create_task(void (*start_routine)(void))
{
    if (task_count >= MAX_TASKS) {
        fprintf(stderr, "[mini Kernel] Error: maximum number of tasks reached (%d)\n", MAX_TASKS);
        return 1;
    }

    if (start_routine == NULL) {
        fprintf(stderr, "[mini Kernel] Error: invalid function (NULL)\n");
        return 1;
    }

    tcb_t *new_task = &tasks[task_count];

    if (getcontext(&(new_task->context)) == -1) {
        perror("[mini Kernel] getcontext failed");
        return 1;
    }

    new_task->stack = (char *)malloc(STACK_SIZE);
    if (new_task->stack == NULL) {
        perror("[mini Kernel] malloc failed");
        return 1;
    }

    new_task->context.uc_stack.ss_sp = new_task->stack;
    new_task->context.uc_stack.ss_size = STACK_SIZE;
    new_task->context.uc_link = &main_context;
    makecontext(&(new_task->context), start_routine, 0);

    new_task->id = task_count;
    new_task->state = READY;

if (task_count == 0) {
    new_task->next = new_task;
    new_task->prev = new_task;
    current_task = new_task;
    last_task = new_task;
} else {
    new_task->next = current_task;
    new_task->prev = last_task;
    last_task->next = new_task;
    current_task->prev = new_task;
    last_task = new_task;
}

    task_count++;
    printf("[mini Kernel] Task %d created successfully.\n", new_task->id);
    return 0;
}

void start_scheduler(void)
{
    if (current_task == NULL || task_count == 0) {
        fprintf(stderr, "[mini Kernel] Error: no tasks created!\n");
        return;
    }

    printf("[mini Kernel] Starting scheduler with %d tasks.\n", task_count);
    current_task->state = RUNNING;
    swapcontext(&main_context, &(current_task->context));
}