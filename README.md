# Embedded C Fundamentals and Task Scheduling

Three individual coursework exercises from **ECE/CSE 474 (Introduction to
Embedded Systems)**, University of Washington — grouped together because
each is a small, self-contained exercise rather than a full lab, not
because they share a single technical theme. Two are foundational C
memory-management homework assignments (compiled and run on an ESP32-S3
via the Arduino framework); the third is an in-class scheduling exercise.

## What's here

### `c-fundamentals/hw1-pointers/` — Homework 1: pointers, aliasing, structs

Three C files, each demonstrating a distinct concept, driven by
`Homework1.ino` which runs all three in sequence over Serial:

- `intro_pointers.c` — pointer declaration, dereferencing, and aliasing
  (two pointers pointing at the same variable).
- `pointer_basics.c` — array memory layout and a from-scratch,
  byte-by-byte `my_memcpy()` implementation (no `<string.h>` `memcpy`).
- `sensor_structs.c` — a `Sensor` struct (id, label, reading), accessed
  both directly and through a pointer, plus a `malloc`/`free`-backed
  array of three simulated sensor records.

Each file also answers the assignment's written conceptual questions
in a header comment (what a pointer is, how aliasing works, why dynamic
allocation matters in embedded systems).

### `c-fundamentals/hw2-arrays-buffers/` — Homework 2: array ops and a circular buffer

Three more C files, run in sequence by `Homework2.ino`:

- `array_ops.c` — `sum_array`, `find_max`, `filter_positive`, and
  `find_max_offset`, all implemented with pointer arithmetic
  (`*(arr + i)`) rather than array-index syntax.
- `array_2d.c` — demonstrates that `matrix[i][j]` and
  `*(&matrix[0][0] + i * cols + j)` are equivalent, then zeroes a 2D
  array through a flattened pointer.
- `sensor_buffer.c` — a complete circular buffer (`SensorBuffer`) with
  `init_buffer`, `is_empty`, `is_full`, `push`, `pop`, and
  `print_buffer`, demonstrated pushing past capacity (rejected) and
  popping/re-pushing.

`HW2_Q4_written_answer.docx` is the assignment's separate written
question (Q4) — included as originally submitted, not reproduced here.

### `esp32-scheduler/` — ICTE 5: function-pointer round-robin scheduler

`ICTE5_FuncPtrScheduler.ino` — an in-class exercise implementing a task
scheduler from scratch using function pointers and a Task Control Block
(`TCBStruct`) holding a `void (*taskFunc)(void)`, task state, and timing
fields. Two variants in one file, selected by the `USE_PART2` flag:

- **Part 1**: each task manages its own timing internally with `millis()`;
  the scheduler just calls every `READY` task once per loop.
- **Part 2**: tasks call a custom `taskSleep(ms)` (renamed from `sleep()`
  to avoid colliding with ESP32's POSIX `unistd.h`) which sets their state
  to `SLEEPING` and records the requested interval; the scheduler tracks
  elapsed time per task and only re-runs a task once its interval has
  elapsed — moving the timing logic out of the tasks and into the
  scheduler itself. Both LEDs blink at deliberately non-aligned rates
  (500 ms and 350 ms) to demonstrate the scheduler handles unsynchronized
  intervals correctly.

## What's original vs. course-provided

The three `.c` files in each homework were course-provided scaffolds with
`// TODO:` markers for each function; the implementations (memcpy,
struct/pointer logic, array operations, circular buffer, and the written
conceptual answers) are the student's own work. `hwlib.h` and the
`Homework*.ino` wrapper files (which redirect `printf` to `Serial.print`
so the same C files run on-device) were course-provided infrastructure,
included here unmodified since the `.c` files depend on them to compile.
ICTE5's scheduler implementation (the TCB struct, both scheduler
variants, and `taskSleep()`) is original work.

## Known issue — `pointer_basics.c` will not compile as submitted

`run_pointer_basics()` prints `arr[i]` and `text[i]` in a loop, but the
`int[5]` and `char[5]` array declarations that were supposed to go above
that loop (marked with a `// TODO:` in the original scaffold) were never
added — only the print loop itself was filled in. As a result this
function references two undeclared identifiers and the file will fail to
compile as-is. This is reported here rather than silently fixed, since
it reflects the actual submitted code. To run this specific file, add
back the missing declarations, e.g.:

```c
int arr[5] = {10, 20, 30, 40, 50};
char text[5] = {'h', 'e', 'l', 'l', 'o'};
```

`intro_pointers.c`, `sensor_structs.c`, and all of Homework 2's files
compile and run correctly.

## AI-assistance disclosure

Per the ECE 474 course's AI-use policy, `intro_pointers.c` and
`pointer_basics.c` carry a `Claude: 578` disclosure tag, `sensor_structs.c`
carries `Claude-578`, and the three Homework 2 files carry `claude: 474`,
`claude : 356`, and `claude : 567` respectively — all noting Claude
assistance in drafting. Keeping these disclosures here rather than
dropping them.

## Hardware / running this code

All three `.ino` sketches target an ESP32-S3 via the Arduino IDE (ESP32
board package) and print their output over Serial at 9600 baud (Homework
1/2) — no external wiring is required for Homework 1 or Homework 2, since
they're pure logic exercises run over serial. ICTE5 requires two LEDs
with series resistors on GPIO 5 and GPIO 6.

To run a homework: open `Homework1.ino` or `Homework2.ino` in the
Arduino IDE (with the corresponding `.c` and `hwlib.h` files in the same
sketch folder), select an ESP32-S3 board, upload, and open the Serial
Monitor at 9600 baud.

## License

MIT — see [LICENSE](LICENSE).
