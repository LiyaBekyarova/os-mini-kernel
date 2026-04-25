# miniOS

A minimal preemptive kernel library written in C. Implements cooperative multitasking using POSIX contexts (`ucontext`) and a real-time interval timer (`SIGALRM`) to drive a round-robin scheduler.

## Architecture

- **TCB (Task Control Block)** — each task holds its own execution context, dedicated stack, ID, and state
- **Scheduler** — triggered by `SIGALRM` every 10ms, cycles through tasks in a circular doubly-linked list
- **Context switching** — uses `swapcontext` / `makecontext` for low-level stack and register management

## API

```c
void *initlibrary(void);
int   create_task(void (*start_routine)(void));
void  start_scheduler(void);
```

| Function | Description |
|---|---|
| `initlibrary` | Initializes internal state and arms the preemption timer |
| `create_task` | Allocates a stack and registers a task function (max 10 tasks) |
| `start_scheduler` | Transfers control to the first task and begins execution |

## Build

```sh
make        # produces ./test
make clean  # removes the binary
```

## Run

```sh
./test
```

Three concurrent tasks (`+`, `-`, `!`) print to stdout as the scheduler preempts them, demonstrating round-robin context switching in action.

## Constraints

- Max tasks: 10 (`MAX_TASKS`)
- Stack size per task: 64 KB (`STACK_SIZE`)
- Timer interval: 10ms (`TIMER_INTERVAL_MS`)
- Platform: POSIX (Linux/macOS)
