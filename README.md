*This project has been created as part of the 42 curriculum by ksener.*

# Codexion

## Description

Codexion is a concurrent simulation written in C with POSIX threads. Each coder
repeatedly acquires two shared dongles to compile, then debugs and refactors.
The simulation demonstrates shared-resource coordination, scheduling, and
shutdown monitoring.

The scheduler can use either FIFO request ordering or EDF (Earliest Deadline
First), where a coder's deadline is based on its last compile time and burnout
limit. The program reports coder state changes with timestamps.

## Instructions

### Requirements

- A C compiler available as `cc`
- GNU Make
- POSIX threads (`pthread`)

### Build

From the repository root, run:

```sh
make
```

This creates the `codexion` executable in the repository root. Build object
files are placed under `src/build/`.

### Run

```sh
./codexion number_of_coders burnout_ms compile_ms debug_ms refactor_ms \
  required_compiles cooldown_ms fifo|edf
```

For example:

```sh
./codexion 3 5000 200 100 100 2 50 fifo
```

Arguments are positional. All durations are in milliseconds. The number of
coders and required compile count must be positive; burnout, compile, debug,
and refactor durations must be positive; cooldown may be zero. The scheduler
must be `fifo` or `edf`.

Useful Make targets:

```sh
make clean  # Remove object files
make fclean # Remove object files and the executable
make re     # Clean and rebuild
```

## Blocking cases handled

- **Deadlock prevention:** Each coder requests both dongles while locking them
  in a consistent pointer order. It marks either dongle as taken only when both
  are available and the request is at the head of both queues. A coder never
  holds one dongle while waiting for the other. A single-coder simulation is
  handled separately because that coder has only one distinct dongle.
- **Waiter ordering:** Each dongle keeps waiting requests in a min-heap. FIFO
  uses a monotonically increasing request ID, with coder ID as a tie-breaker;
  EDF uses the coder's burnout deadline. The same priority is used for both
  dongle queues, so a request must be at the head of both to proceed. EDF
  prioritizes deadlines rather than promising a strict maximum wait time.
- **Cooldown:** A released dongle records its next available time. The queue
  heads are checked together; a request proceeds only after both dongles are
  available and their cooldowns have elapsed. Waiting coder pairs retry after
  a short sleep without holding either dongle.
- **Burnout and completion:** The monitor checks each coder's last compile time
  and compile count while holding the simulation mutex. It checks at roughly
  500-microsecond intervals, so detection is bounded by the polling interval
  plus operating-system scheduling delay. Coders that reached the required
  compile count are not marked as burned out.
- **Shutdown wake-up:** When burnout or completion ends the simulation, the
  monitor marks the shared state and broadcasts to dongle condition variables
  so blocked coders can observe shutdown and exit.
- **Log serialization:** A dedicated print mutex makes each status line a
  serialized output operation, preventing interleaved log messages.

## Thread synchronization mechanisms

- **`pthread_mutex_t`:** Each dongle has a mutex protecting its `is_taken`
  state, availability time, and request heap. The simulation mutex protects
  `is_over`, compile counts, and last-compile timestamps shared with the
  monitor. A separate print mutex serializes status output.
- **`pthread_cond_t`:** Each dongle has a condition variable, and releases and
  shutdown broadcast notifications on it. Multi-coder pair requests retry
  their shared availability predicate after a short sleep, with neither
  dongle locked while they wait.
- **Communication with the monitor:** A coder updates `last_compile` and
  `compile_count` under the simulation mutex. The monitor reads those fields
  under the same mutex, so it cannot observe a partially updated state. The
  monitor sets `is_over` under that mutex; coders check it through the same
  synchronization path. Pair-request loops check the shutdown state on each
  retry; the monitor also broadcasts to dongle condition variables at shutdown.
- **Custom events:** There is no separate custom event abstraction in this
  implementation. Condition variables provide notifications, and the shared
  state predicates protected by mutexes determine whether a woken thread may
  proceed.

## Resources

- [What's a pthread?](https://stackoverflow.com/questions/15127279/whats-a-pthread)
- [Pthreads programming (Carnegie Mellon University)](https://www.cs.cmu.edu/afs/cs/academic/class/15492-f07/www/pthreads.html)
- [Dining Philosophers Problem](https://www.geeksforgeeks.org/operating-systems/dining-philosophers-problem/)
- [`pthread_mutex_lock` manual](https://man7.org/linux/man-pages/man3/pthread_mutex_lock.3.html)
- [`pthread_cond_wait` manual](https://man7.org/linux/man-pages/man3/pthread_cond_wait.3.html)

AI assistance was used to help reorganize the source-file layout, update the
Makefile paths, address Norminette formatting, and draft this README. The
descriptions of scheduling and synchronization were written to reflect the
implementation in `src/`.
