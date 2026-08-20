// ============================================================
// ICTE 5: Function Pointer Scheduler (Part 1 & Part 2)
// Course:  CSE/ECE 474 - University of Washington
// Board:   ESP32-S3
// ============================================================
// HARDWARE:
//   LED1 -> GPIO 5  (blinks at ~500ms / 1Hz)
//   LED2 -> GPIO 6  (blinks at ~300ms / ~1.67Hz)
//   Both LEDs wired with series resistors to GND.
// ============================================================

// --- Pin Definitions ---
#define LED1_PIN  5
#define LED2_PIN  6

// Forward declaration — needed because Arduino's prototype generator
// gets confused by the TCBStruct* global that sits between taskSleep()
// and the task functions that call it.
void taskSleep(unsigned long d_ms);

// ============================================================
// PART 1: Task Table Scheduler with TCB
// ============================================================

// Task states
typedef enum {
  READY,
  RUNNING,
  SLEEPING
} TaskState;

// Task Control Block
typedef struct {
  void (*taskFunc)(void);   // Function pointer to the task
  TaskState state;          // Current state of the task
  unsigned long interval;   // (Part 2) Delay in ms before next run
  unsigned long lastRun;    // (Part 2) Timestamp of last execution
} TCBStruct;

// ---- Part 1 Task Functions ----
// These use millis() internally for timing (Part 1 style).

void task_blink_LED1(void) {
  static unsigned long lastToggle = 0;
  static bool ledState = false;
  if (millis() - lastToggle >= 500) {  // 1 Hz blink
    lastToggle = millis();
    ledState = !ledState;
    digitalWrite(LED1_PIN, ledState ? HIGH : LOW);
  }
}

void task_blink_LED2(void) {
  static unsigned long lastToggle = 0;
  static bool ledState = false;
  if (millis() - lastToggle >= 300) {  // ~1.67 Hz blink
    lastToggle = millis();
    ledState = !ledState;
    digitalWrite(LED2_PIN, ledState ? HIGH : LOW);
  }
}

// Task table for Part 1
#define NUM_TASKS_P1  2
TCBStruct taskTable_P1[NUM_TASKS_P1] = {
  { task_blink_LED1, READY, 0, 0 },
  { task_blink_LED2, READY, 0, 0 }
};

// Round-robin scheduler for Part 1
void run_scheduler_P1(void) {
  for (int i = 0; i < NUM_TASKS_P1; i++) {
    if (taskTable_P1[i].state == READY) {
      taskTable_P1[i].state = RUNNING;
      taskTable_P1[i].taskFunc();          // Call the task via function pointer
      taskTable_P1[i].state = READY;
    }
  }
}

// ============================================================
// PART 2: Sleep()-Based Scheduling
// ============================================================
// sleep() sets a task to SLEEPING and stores the interval.
// The scheduler only runs a task once its interval has elapsed.
// Tasks no longer manage time themselves — the scheduler does.

// ---- Part 2 Task Functions ----
// No millis() calls here — they just toggle and call sleep().

TCBStruct* currentTask = NULL;   // Pointer to the currently running task

// Named taskSleep() to avoid collision with POSIX sleep() in ESP32's unistd.h
void taskSleep(unsigned long d_ms) {
  if (currentTask != NULL) {
    currentTask->interval = d_ms;
    currentTask->state = SLEEPING;
  }
}

void task2_blink_LED1(void) {
  static bool ledState = false;
  ledState = !ledState;
  digitalWrite(LED1_PIN, ledState ? HIGH : LOW);
  taskSleep(500);   // Request 500ms sleep — 1 Hz
}

void task2_blink_LED2(void) {
  static bool ledState = false;
  ledState = !ledState;
  digitalWrite(LED2_PIN, ledState ? HIGH : LOW);
  taskSleep(350);   // Request 350ms sleep — ~1.43 Hz (not a multiple of 500)
}

// Task table for Part 2
#define NUM_TASKS_P2  2
TCBStruct taskTable_P2[NUM_TASKS_P2] = {
  { task2_blink_LED1, READY, 500, 0 },
  { task2_blink_LED2, READY, 350, 0 }
};

// Round-robin scheduler for Part 2
// Only runs a task if it is READY, or if it is SLEEPING and its interval has elapsed.
void run_scheduler_P2(void) {
  unsigned long now = millis();
  for (int i = 0; i < NUM_TASKS_P2; i++) {
    if (taskTable_P2[i].state == SLEEPING) {
      // Wake up if enough time has passed since last run
      if (now - taskTable_P2[i].lastRun >= taskTable_P2[i].interval) {
        taskTable_P2[i].state = READY;
      }
    }
    if (taskTable_P2[i].state == READY) {
      taskTable_P2[i].state = RUNNING;
      currentTask = &taskTable_P2[i];       // Set global pointer for sleep()
      taskTable_P2[i].taskFunc();            // Call the task via function pointer
      taskTable_P2[i].lastRun = millis();    // Record when it ran
      currentTask = NULL;
      // Note: task will have called sleep(), setting state back to SLEEPING
    }
  }
}

// ============================================================
// Arduino Setup & Loop
// ============================================================

// Toggle this flag to switch between Part 1 and Part 2 behavior.
// Set USE_PART2 = false to run Part 1, true to run Part 2.
#define USE_PART2  true

void setup() {
  pinMode(LED1_PIN, OUTPUT);
  pinMode(LED2_PIN, OUTPUT);
  digitalWrite(LED1_PIN, LOW);
  digitalWrite(LED2_PIN, LOW);
}

void loop() {
  if (USE_PART2) {
    run_scheduler_P2();
  } else {
    run_scheduler_P1();
  }
}
