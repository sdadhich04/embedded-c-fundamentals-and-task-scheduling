# Embedded C Fundamentals and Task Scheduling

Embedded-C exercises for ECE/CSE 474, organized as two C-fundamentals sketches and one ESP32-S3 task-scheduling sketch.

## What it does

- `c-fundamentals/hw1-pointers/` demonstrates pointer dereferencing and aliasing, a byte-wise `my_memcpy`, `Sensor` structs, and heap allocation with `malloc`/`free`.
- `c-fundamentals/hw2-arrays-buffers/` implements pointer-arithmetic array operations, flattened access to a 2D array, and a `SensorBuffer` ring buffer. The ring buffer has five storage slots and leaves one slot unused to distinguish full from empty.
- `esp32-scheduler/ICTE5_FuncPtrScheduler.ino` implements two round-robin task-table variants with function pointers and task states. Part 1 lets each LED task time itself with `millis()`; Part 2 records a sleep interval in the task control block and wakes tasks when that interval has elapsed.

## Hardware and tools

- ESP32-S3 and the Arduino environment (`.ino` sketches).
- The two C-fundamentals sketches send output through `Serial` at 9600 baud.
- The scheduler uses LEDs on GPIO 5 and GPIO 6; its source comments specify series resistors to ground.

## Run

1. Open one sketch in the Arduino IDE:
   - `c-fundamentals/hw1-pointers/Homework1.ino`
   - `c-fundamentals/hw2-arrays-buffers/Homework2.ino`
   - `esp32-scheduler/ICTE5_FuncPtrScheduler.ino`
2. Select an ESP32-S3 target and upload it.
3. For the C-fundamentals sketches, open Serial Monitor at 9600 baud. For the scheduler, wire the LEDs as described above.

The scheduler selects Part 2 by default with `#define USE_PART2 true`; set it to `false` to use Part 1.

### Known limitation

`c-fundamentals/hw1-pointers/pointer_basics.c` prints `arr` and `text`, but does not declare either identifier. As checked in, that source will not compile until those arrays are defined.

## Credits

The scheduler source identifies the course as CSE/ECE 474 at the University of Washington. The repository's initial commit is attributed to Sparsh Dadhich. Several C source files contain `Claude` attribution tags; those tags are retained unchanged.

## License

[MIT](LICENSE)
