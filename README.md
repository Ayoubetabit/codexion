*This project has been created as part of the 42 curriculum by atabit*

# Codexion

Codexion is a multithreaded C simulation inspired by the Dining Philosophers problem.

Several coders work around a shared Quantum Compiler. Each coder repeatedly performs three activities:

1. **Compile** — requires two adjacent dongles.
2. **Debug**
3. **Refactor**

The simulation ends when either:

* every coder has completed the required number of compilations, or
* a coder burns out because they failed to start compiling before their deadline.

## Usage

```bash
./codexion number_of_coders time_to_burnout time_to_compile \
time_to_debug time_to_refactor number_of_compiles_required \
dongle_cooldown scheduler
```

Example:

```bash
./codexion 5 800 200 200 200 3 100 fifo
```

### Arguments

| Argument                      | Description                                                    |
| ----------------------------- | -------------------------------------------------------------- |
| `number_of_coders`            | Number of coders and dongles                                   |
| `time_to_burnout`             | Maximum time allowed before a coder must start compiling again |
| `time_to_compile`             | Time spent compiling while holding two dongles                 |
| `time_to_debug`               | Time spent debugging                                           |
| `time_to_refactor`            | Time spent refactoring                                         |
| `number_of_compiles_required` | Number of compilations required for every coder                |
| `dongle_cooldown`             | Time a dongle remains unavailable after being released         |
| `scheduler`                   | Dongle arbitration policy: `fifo` or `edf`                     |

These arguments are mandatory. `scheduler` must be exactly `fifo` or `edf`.

## Scheduling

### FIFO

**First In, First Out**.

When several coders request the same dongle, the coder who requested it first gets priority.

### EDF

**Earliest Deadline First**.

The coder with the earliest compilation deadline gets priority.

A coder's deadline is:

```text
last_compile_start + time_to_burnout
```

## Dongles

There is one dongle between every pair of coders.

Each coder therefore has:

* one left dongle (first)
* one right dongle (second)

To compile, both dongles must be acquired simultaneously. Each dongle's state must be protected with a mutex to prevent multiple coders from acquiring it at the same time.

### Dongle cooldown

After a dongle is released, it cannot immediately be reused.

It remains unavailable until:

```text
dongle_cooldown
```

milliseconds have elapsed.

## Threading

Each coder is represented by its own POSIX thread using `pthread_create()`.

The simulation also uses a monitor thread to detect:

* coder burnout
* completion of the required number of compilations
* simulation termination

Synchronization is handled using POSIX mutexes and condition variables.

The project uses functions such as:

```text
pthread_create
pthread_join
pthread_mutex_init
pthread_mutex_lock
pthread_mutex_unlock
pthread_mutex_destroy
pthread_cond_init
pthread_cond_wait
pthread_cond_broadcast
pthread_cond_destroy
```

These are part of the allowed functions for the mandatory project.

## Coder Communication

Coders must not communicate directly with each other.

The arbitration of dongles is handled through the shared dongle state and scheduler rather than direct coder-to-coder communication.

## Simulation Flow

A coder follows this cycle:

```text
        ┌───────────┐
        │  Compile  │
        │  2 dongles│
        └─────┬─────┘
              │
              ▼
        ┌───────────┐
        │   Debug   │
        └─────┬─────┘
              │
              ▼
        ┌───────────┐
        │ Refactor  │
        └─────┬─────┘
              │
              ▼
       Request dongles
              │
              └──────────────► Compile
```

The coder must start compiling again before its burnout deadline.

## Output

State changes are printed in milliseconds using the required format:

```text
timestamp coder has taken a dongle
timestamp coder is compiling
timestamp coder is debugging
timestamp coder is refactoring
timestamp coder burned out
```

Example:

```text
0 1 has taken a dongle
1 1 has taken a dongle
1 1 is compiling
201 1 is debugging
401 1 is refactoring
402 2 has taken a dongle
403 2 has taken a dongle
403 2 is compiling
603 2 is debugging
803 2 is refactoring
1204 3 burned out
```

Burnout must be reported within approximately **10 ms** of the actual burnout time.

## Requirements

* No global variables.
* One thread per coder.
* One dongle between each pair of coders.
* Dongle state protected by mutexes.
* Dongle cooldown must be respected.
* FIFO and EDF scheduling must be supported.
* Coders must not communicate directly with each other.
* The program must stop correctly on burnout.
* The program must stop when all coders complete the required number of compilations.
* The program must be free of data races.
* A `README.md` must be present at the root of the repository.

## Build

```bash
make
```

Available Makefile targets:

```bash
make
make clean
make fclean
make re
```

## Testing

Useful tests should include:

* small numbers of coders
* one coder
* many coders
* very small burnout times
* long dongle cooldowns
* FIFO scheduling
* EDF scheduling
* successful completion without burnout
* burnout while coders are waiting for dongles
* execution under Valgrind/Helgrind

Example:

```bash
valgrind --tool=helgrind ./codexion 9 3550 100 20 20 2 600 edf
```

Helgrind can be useful for detecting incorrect mutex/condition-variable usage and data races during development.
